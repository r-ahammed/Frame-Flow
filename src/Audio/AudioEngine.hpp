#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace frameflow::audio {

/**
 * @brief RAII OpenAL audio buffer owning an ALuint buffer handle.
 */
class AudioBuffer {
public:
    AudioBuffer() = default;
    ~AudioBuffer();

    AudioBuffer(const AudioBuffer&) = delete;
    AudioBuffer& operator=(const AudioBuffer&) = delete;
    AudioBuffer(AudioBuffer&& other) noexcept;
    AudioBuffer& operator=(AudioBuffer&& other) noexcept;

    bool CreateFromPcm16(const int16_t* samples, size_t sampleCount, int channels, int sampleRate);
    bool LoadWavFile(const std::string& filePath);
    void Shutdown();

    bool IsValid() const { return bufferId_ != 0; }
    unsigned int GetId() const { return bufferId_; }

private:
    unsigned int bufferId_ = 0;
};

/**
 * @brief RAII OpenAL audio source for 2D/3D playback.
 */
class AudioSource {
public:
    AudioSource() = default;
    ~AudioSource();

    AudioSource(const AudioSource&) = delete;
    AudioSource& operator=(const AudioSource&) = delete;
    AudioSource(AudioSource&& other) noexcept;
    AudioSource& operator=(AudioSource&& other) noexcept;

    bool Create();
    void Shutdown();

    void Play(const AudioBuffer& buffer, bool loop = false, float gain = 1.0f);
    void Stop();
    void SetGain(float gain);
    bool IsPlaying() const;

    bool IsValid() const { return sourceId_ != 0; }

private:
    unsigned int sourceId_ = 0;
};

/**
 * @brief RAII OpenAL Soft device and context manager.
 */
class AudioEngine {
public:
    AudioEngine() = default;
    ~AudioEngine();

    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    bool Initialize();
    void Shutdown();
    bool IsInitialized() const { return device_ != nullptr && context_ != nullptr; }

private:
    void* device_ = nullptr;
    void* context_ = nullptr;
};

}  // namespace frameflow::audio
