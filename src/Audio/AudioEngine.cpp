#include "Audio/AudioEngine.hpp"
#include "Core/Logger.hpp"

#include <AL/al.h>
#include <AL/alc.h>

#include <algorithm>
#include <cstring>
#include <fstream>
#include <vector>

namespace frameflow::audio {

AudioBuffer::~AudioBuffer() {
    Shutdown();
}

AudioBuffer::AudioBuffer(AudioBuffer&& other) noexcept
    : bufferId_(other.bufferId_) {
    other.bufferId_ = 0;
}

AudioBuffer& AudioBuffer::operator=(AudioBuffer&& other) noexcept {
    if (this != &other) {
        Shutdown();
        bufferId_ = other.bufferId_;
        other.bufferId_ = 0;
    }
    return *this;
}

bool AudioBuffer::CreateFromPcm16(const int16_t* samples, size_t sampleCount, int channels, int sampleRate) {
    Shutdown();
    if (samples == nullptr || sampleCount == 0 || (channels != 1 && channels != 2) || sampleRate <= 0) {
        return false;
    }

    alGenBuffers(1, &bufferId_);
    if (alGetError() != AL_NO_ERROR || bufferId_ == 0) {
        bufferId_ = 0;
        return false;
    }

    const ALenum format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
    const ALsizei sizeBytes = static_cast<ALsizei>(sampleCount * sizeof(int16_t));
    alBufferData(bufferId_, format, samples, sizeBytes, sampleRate);
    if (alGetError() != AL_NO_ERROR) {
        Shutdown();
        return false;
    }
    return true;
}

bool AudioBuffer::LoadWavFile(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        core::LogError("Audio", "Failed to open WAV file: " + filePath);
        return false;
    }

    char riffHeader[12]{};
    file.read(riffHeader, 12);
    if (std::memcmp(riffHeader, "RIFF", 4) != 0 || std::memcmp(riffHeader + 8, "WAVE", 4) != 0) {
        core::LogError("Audio", "Invalid WAV header: " + filePath);
        return false;
    }

    uint16_t audioFormat = 0;
    uint16_t numChannels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    std::vector<int16_t> pcmData;

    while (file.good()) {
        char chunkId[4]{};
        uint32_t chunkSize = 0;
        if (!file.read(chunkId, 4) || !file.read(reinterpret_cast<char*>(&chunkSize), 4)) {
            break;
        }

        if (std::memcmp(chunkId, "fmt ", 4) == 0 && chunkSize >= 16) {
            uint32_t byteRate = 0;
            uint16_t blockAlign = 0;
            file.read(reinterpret_cast<char*>(&audioFormat), 2);
            file.read(reinterpret_cast<char*>(&numChannels), 2);
            file.read(reinterpret_cast<char*>(&sampleRate), 4);
            file.read(reinterpret_cast<char*>(&byteRate), 4);
            file.read(reinterpret_cast<char*>(&blockAlign), 2);
            file.read(reinterpret_cast<char*>(&bitsPerSample), 2);
            if (chunkSize > 16) {
                file.seekg(static_cast<std::streamoff>(chunkSize - 16), std::ios::cur);
            }
        } else if (std::memcmp(chunkId, "data", 4) == 0 && chunkSize > 0) {
            pcmData.resize(chunkSize / sizeof(int16_t));
            file.read(reinterpret_cast<char*>(pcmData.data()), static_cast<std::streamsize>(pcmData.size() * sizeof(int16_t)));
        } else {
            file.seekg(static_cast<std::streamoff>(chunkSize), std::ios::cur);
        }
    }

    if (audioFormat != 1 || bitsPerSample != 16 || pcmData.empty()) {
        core::LogError("Audio", "Unsupported WAV format (requires 16-bit PCM): " + filePath);
        return false;
    }

    return CreateFromPcm16(pcmData.data(), pcmData.size(), static_cast<int>(numChannels), static_cast<int>(sampleRate));
}

void AudioBuffer::Shutdown() {
    if (bufferId_ != 0) {
        alDeleteBuffers(1, &bufferId_);
        bufferId_ = 0;
    }
}

AudioSource::~AudioSource() {
    Shutdown();
}

AudioSource::AudioSource(AudioSource&& other) noexcept
    : sourceId_(other.sourceId_) {
    other.sourceId_ = 0;
}

AudioSource& AudioSource::operator=(AudioSource&& other) noexcept {
    if (this != &other) {
        Shutdown();
        sourceId_ = other.sourceId_;
        other.sourceId_ = 0;
    }
    return *this;
}

bool AudioSource::Create() {
    Shutdown();
    alGenSources(1, &sourceId_);
    if (alGetError() != AL_NO_ERROR || sourceId_ == 0) {
        sourceId_ = 0;
        return false;
    }
    return true;
}

void AudioSource::Shutdown() {
    if (sourceId_ != 0) {
        alSourceStop(sourceId_);
        alDeleteSources(1, &sourceId_);
        sourceId_ = 0;
    }
}

void AudioSource::Play(const AudioBuffer& buffer, bool loop, float gain) {
    if (!IsValid() || !buffer.IsValid()) {
        return;
    }
    alSourceStop(sourceId_);
    alSourcei(sourceId_, AL_BUFFER, static_cast<ALint>(buffer.GetId()));
    alSourcei(sourceId_, AL_LOOPING, loop ? AL_TRUE : AL_FALSE);
    alSourcef(sourceId_, AL_GAIN, std::clamp(gain, 0.0f, 4.0f));
    alSourcePlay(sourceId_);
}

void AudioSource::Stop() {
    if (IsValid()) {
        alSourceStop(sourceId_);
    }
}

void AudioSource::SetGain(float gain) {
    if (IsValid()) {
        alSourcef(sourceId_, AL_GAIN, std::clamp(gain, 0.0f, 4.0f));
    }
}

bool AudioSource::IsPlaying() const {
    if (!IsValid()) {
        return false;
    }
    ALint state = AL_STOPPED;
    alGetSourcei(sourceId_, AL_SOURCE_STATE, &state);
    return state == AL_PLAYING;
}

AudioEngine::~AudioEngine() {
    Shutdown();
}

bool AudioEngine::Initialize() {
    if (IsInitialized()) {
        return true;
    }

    ALCdevice* dev = alcOpenDevice(nullptr);
    if (dev == nullptr) {
        core::LogWarn("Audio", "No OpenAL audio output device available.");
        return false;
    }

    ALCcontext* ctx = alcCreateContext(dev, nullptr);
    if (ctx == nullptr || alcMakeContextCurrent(ctx) != ALC_TRUE) {
        core::LogError("Audio", "Failed to create or activate OpenAL context.");
        if (ctx != nullptr) {
            alcDestroyContext(ctx);
        }
        alcCloseDevice(dev);
        return false;
    }

    device_ = dev;
    context_ = ctx;
    core::LogInfo("Audio", "OpenAL Soft AudioEngine initialized.");
    return true;
}

void AudioEngine::Shutdown() {
    if (context_ != nullptr) {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(static_cast<ALCcontext*>(context_));
        context_ = nullptr;
    }
    if (device_ != nullptr) {
        alcCloseDevice(static_cast<ALCdevice*>(device_));
        device_ = nullptr;
    }
}

}  // namespace frameflow::audio
