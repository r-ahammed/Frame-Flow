#pragma once

#include "Audio/AudioMixer.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::audio {

enum class SfxPreset {
    Footstep = 0,
    Impact,
    DoorCreak,
    Explosion,
    SwordWhoosh
};

struct SubtitleCue {
    double startTimeSeconds = 0.0;
    double durationSeconds = 2.0;
    std::string speaker;
    std::string text;
    std::string wavFilePath;
};

/**
 * @brief Procedural SFX WAV synthesizer and timed Voiceover/Subtitle cue manager.
 */
class AudioCueLibrary {
public:
    static std::vector<int16_t> SynthesizeStereoSfx(SfxPreset preset, int sampleRate = 48000);
    static bool ExportSfxWav(SfxPreset preset, const std::string& outputWavPath, int sampleRate = 48000);

    void AddSubtitleCue(SubtitleCue cue);
    const SubtitleCue* GetActiveSubtitle(double timeSeconds) const;
    const std::vector<SubtitleCue>& GetSubtitles() const noexcept { return subtitles_; }
    std::vector<AudioMixClip> BuildVoiceoverMixClips(float gain = 1.0f) const;
    std::string ExportSubtitlesSrt() const;
    void Clear() { subtitles_.clear(); }

private:
    std::vector<SubtitleCue> subtitles_;
};

}  // namespace frameflow::audio
