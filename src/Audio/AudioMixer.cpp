#include "Audio/AudioMixer.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>

namespace frameflow::audio {

namespace {
uint16_t ReadU16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}
uint32_t ReadU32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}
}  // namespace

bool AudioMixer::LoadWavPcm16(
    const std::string& filePath,
    int& outSampleRate,
    int& outChannels,
    std::vector<int16_t>& outSamples
) {
    std::ifstream in(filePath, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        return false;
    }

    const std::streamsize fileSize = in.tellg();
    if (fileSize < 44) {
        return false;
    }
    in.seekg(0, std::ios::beg);

    std::vector<uint8_t> bytes(static_cast<size_t>(fileSize));
    if (!in.read(reinterpret_cast<char*>(bytes.data()), fileSize)) {
        return false;
    }

    if (std::memcmp(bytes.data(), "RIFF", 4) != 0 ||
        std::memcmp(bytes.data() + 8, "WAVE", 4) != 0) {
        return false;
    }

    uint16_t audioFormat = 0;
    uint16_t channels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    const uint8_t* dataPtr = nullptr;
    uint32_t dataSize = 0;

    size_t offset = 12;
    while (offset + 8 <= bytes.size()) {
        const char* chunkId = reinterpret_cast<const char*>(bytes.data() + offset);
        const uint32_t chunkSize = ReadU32(bytes.data() + offset + 4);
        offset += 8;
        if (offset + chunkSize > bytes.size()) {
            break;
        }

        if (std::memcmp(chunkId, "fmt ", 4) == 0 && chunkSize >= 16) {
            audioFormat = ReadU16(bytes.data() + offset);
            channels = ReadU16(bytes.data() + offset + 2);
            sampleRate = ReadU32(bytes.data() + offset + 4);
            bitsPerSample = ReadU16(bytes.data() + offset + 14);
        } else if (std::memcmp(chunkId, "data", 4) == 0) {
            dataPtr = bytes.data() + offset;
            dataSize = chunkSize;
        }
        offset += chunkSize + (chunkSize & 1u);
    }

    if (audioFormat != 1 || bitsPerSample != 16 || (channels != 1 && channels != 2) ||
        sampleRate == 0 || dataPtr == nullptr || dataSize < 2) {
        return false;
    }

    const size_t sampleCount = dataSize / sizeof(int16_t);
    outSamples.resize(sampleCount);
    std::memcpy(outSamples.data(), dataPtr, sampleCount * sizeof(int16_t));
    outSampleRate = static_cast<int>(sampleRate);
    outChannels = static_cast<int>(channels);
    return true;
}

bool AudioMixer::WriteStereoWavPcm16(
    const std::string& filePath,
    int sampleRate,
    const std::vector<int16_t>& interleavedStereoSamples
) {
    if (sampleRate <= 0 || (interleavedStereoSamples.size() % 2) != 0) {
        return false;
    }

    std::ofstream out(filePath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    const uint32_t dataBytes = static_cast<uint32_t>(interleavedStereoSamples.size() * sizeof(int16_t));
    const uint32_t riffSize = 36u + dataBytes;
    const uint32_t fmtSize = 16u;
    const uint16_t pcmFmt = 1u;
    const uint16_t channels = 2u;
    const uint32_t sr = static_cast<uint32_t>(sampleRate);
    const uint32_t byteRate = sr * channels * 2u;
    const uint16_t blockAlign = channels * 2u;
    const uint16_t bits = 16u;

    out.write("RIFF", 4);
    out.write(reinterpret_cast<const char*>(&riffSize), 4);
    out.write("WAVE", 4);
    out.write("fmt ", 4);
    out.write(reinterpret_cast<const char*>(&fmtSize), 4);
    out.write(reinterpret_cast<const char*>(&pcmFmt), 2);
    out.write(reinterpret_cast<const char*>(&channels), 2);
    out.write(reinterpret_cast<const char*>(&sr), 4);
    out.write(reinterpret_cast<const char*>(&byteRate), 4);
    out.write(reinterpret_cast<const char*>(&blockAlign), 2);
    out.write(reinterpret_cast<const char*>(&bits), 2);
    out.write("data", 4);
    out.write(reinterpret_cast<const char*>(&dataBytes), 4);
    if (!interleavedStereoSamples.empty()) {
        out.write(reinterpret_cast<const char*>(interleavedStereoSamples.data()),
                  static_cast<std::streamsize>(dataBytes));
    }
    return out.good();
}

bool AudioMixer::MixToStereoWav(
    const std::vector<AudioMixClip>& clips,
    double totalDurationSeconds,
    int outputSampleRate,
    const std::string& outputWavPath
) {
    if (outputSampleRate <= 0 || totalDurationSeconds <= 0.0) {
        return false;
    }

    const size_t totalFrames = static_cast<size_t>(std::ceil(totalDurationSeconds * outputSampleRate));
    std::vector<float> mixBuffer(totalFrames * 2, 0.0f);

    for (const auto& clip : clips) {
        int srcRate = 0;
        int srcChannels = 0;
        std::vector<int16_t> srcSamples;
        if (!LoadWavPcm16(clip.wavFilePath, srcRate, srcChannels, srcSamples)) {
            continue;
        }

        const size_t srcFrames = srcSamples.size() / static_cast<size_t>(srcChannels);
        if (srcFrames == 0) {
            continue;
        }

        const double srcTotalSec = static_cast<double>(srcFrames) / static_cast<double>(srcRate);
        const double inSec = std::max(0.0, clip.inOffsetSeconds);
        if (inSec >= srcTotalSec) {
            continue;
        }

        const double availSec = srcTotalSec - inSec;
        const double clipLenSec = (clip.durationSeconds > 0.0)
            ? std::min(clip.durationSeconds, availSec)
            : availSec;

        const double startSec = std::max(0.0, clip.startTimeSeconds);
        const size_t outStartFrame = static_cast<size_t>(startSec * outputSampleRate);
        const size_t outClipFrames = static_cast<size_t>(clipLenSec * outputSampleRate);
        const float panClamped = std::clamp(clip.pan, -1.0f, 1.0f);
        const float leftGain = clip.gain * (1.0f - std::max(0.0f, panClamped));
        const float rightGain = clip.gain * (1.0f + std::min(0.0f, panClamped));

        for (size_t i = 0; i < outClipFrames; ++i) {
            const size_t outFrame = outStartFrame + i;
            if (outFrame >= totalFrames) {
                break;
            }

            const double tClip = static_cast<double>(i) / static_cast<double>(outputSampleRate);
            float env = 1.0f;
            if (clip.fadeInSeconds > 0.0 && tClip < clip.fadeInSeconds) {
                env *= static_cast<float>(tClip / clip.fadeInSeconds);
            }
            if (clip.fadeOutSeconds > 0.0 && (clipLenSec - tClip) < clip.fadeOutSeconds) {
                env *= static_cast<float>(std::max(0.0, clipLenSec - tClip) / clip.fadeOutSeconds);
            }
            if (!clip.gainEnvelope.IsEmpty()) {
                env *= std::max(0.0f, clip.gainEnvelope.Evaluate(startSec + tClip, 1.0f));
            }

            const double srcPos = (inSec + tClip) * static_cast<double>(srcRate);
            const size_t s0 = std::min(static_cast<size_t>(srcPos), srcFrames - 1);
            const size_t s1 = std::min(s0 + 1, srcFrames - 1);
            const float frac = static_cast<float>(srcPos - static_cast<double>(s0));

            float sampleL = 0.0f;
            float sampleR = 0.0f;
            if (srcChannels == 1) {
                const float v = (1.0f - frac) * static_cast<float>(srcSamples[s0]) +
                                frac * static_cast<float>(srcSamples[s1]);
                sampleL = v / 32768.0f;
                sampleR = sampleL;
            } else {
                const float l = (1.0f - frac) * static_cast<float>(srcSamples[s0 * 2]) +
                                frac * static_cast<float>(srcSamples[s1 * 2]);
                const float r = (1.0f - frac) * static_cast<float>(srcSamples[s0 * 2 + 1]) +
                                frac * static_cast<float>(srcSamples[s1 * 2 + 1]);
                sampleL = l / 32768.0f;
                sampleR = r / 32768.0f;
            }

            mixBuffer[outFrame * 2] += sampleL * leftGain * env;
            mixBuffer[outFrame * 2 + 1] += sampleR * rightGain * env;
        }
    }

    std::vector<int16_t> pcmOut(mixBuffer.size());
    for (size_t i = 0; i < mixBuffer.size(); ++i) {
        const float clamped = std::clamp(mixBuffer[i], -1.0f, 1.0f);
        pcmOut[i] = static_cast<int16_t>(clamped * 32767.0f);
    }

    return WriteStereoWavPcm16(outputWavPath, outputSampleRate, pcmOut);
}

}  // namespace frameflow::audio
