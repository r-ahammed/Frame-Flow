#pragma once

#include "Audio/AudioEnvelope.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::audio {

struct AudioMixClip {
    std::string wavFilePath;
    double startTimeSeconds = 0.0;
    double inOffsetSeconds = 0.0;
    double durationSeconds = -1.0;  // <= 0 uses full source length from inOffset
    float gain = 1.0f;
    float pan = 0.0f;               // -1.0 (left) to +1.0 (right)
    double fadeInSeconds = 0.0;
    double fadeOutSeconds = 0.0;
    AudioEnvelope gainEnvelope;
};

/**
 * @brief Offline stereo 16-bit PCM WAV mixer for timeline audio tracks,
 *        panning, fade automation, and FFmpeg MP4 audio synchronization.
 */
class AudioMixer {
public:
    static bool LoadWavPcm16(
        const std::string& filePath,
        int& outSampleRate,
        int& outChannels,
        std::vector<int16_t>& outSamples
    );

    static bool WriteStereoWavPcm16(
        const std::string& filePath,
        int sampleRate,
        const std::vector<int16_t>& interleavedStereoSamples
    );

    static bool MixToStereoWav(
        const std::vector<AudioMixClip>& clips,
        double totalDurationSeconds,
        int outputSampleRate,
        const std::string& outputWavPath
    );
};

}  // namespace frameflow::audio
