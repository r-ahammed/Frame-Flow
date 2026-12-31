#include "Audio/AudioCueLibrary.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <sstream>

namespace frameflow::audio {

namespace {
constexpr float kTwoPi = 6.283185307f;

float PseudoNoise(std::uint32_t& state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return (static_cast<float>(state & 0xFFFFu) / 32767.5f) - 1.0f;
}

std::string FormatSrtTime(double seconds) {
    const double clamped = std::max(0.0, seconds);
    const int totalMs = static_cast<int>(std::round(clamped * 1000.0));
    const int ms = totalMs % 1000;
    const int totalSec = totalMs / 1000;
    const int sec = totalSec % 60;
    const int min = (totalSec / 60) % 60;
    const int hr = totalSec / 3600;
    char buf[32]{};
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d,%03d", hr, min, sec, ms);
    return buf;
}
}  // namespace

std::vector<int16_t> AudioCueLibrary::SynthesizeStereoSfx(SfxPreset preset, int sampleRate) {
    const int sr = std::max(8000, sampleRate);
    double durationSec = 0.25;
    switch (preset) {
        case SfxPreset::Footstep:    durationSec = 0.16; break;
        case SfxPreset::Impact:      durationSec = 0.28; break;
        case SfxPreset::DoorCreak:   durationSec = 0.55; break;
        case SfxPreset::Explosion:   durationSec = 0.90; break;
        case SfxPreset::SwordWhoosh: durationSec = 0.32; break;
    }

    const size_t frames = static_cast<size_t>(durationSec * sr);
    std::vector<int16_t> pcm(frames * 2, 0);
    std::uint32_t rng = 0x12345678u;
    float phase = 0.0f;

    for (size_t i = 0; i < frames; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(sr);
        const float u = static_cast<float>(i) / static_cast<float>(std::max<size_t>(1, frames));
        float sample = 0.0f;

        switch (preset) {
            case SfxPreset::Footstep: {
                const float env = std::exp(-t * 28.0f);
                sample = (std::sin(kTwoPi * 115.0f * t) * 0.6f + PseudoNoise(rng) * 0.4f) * env;
                break;
            }
            case SfxPreset::Impact: {
                const float env = std::exp(-t * 16.0f);
                const float freq = 180.0f * std::exp(-t * 8.0f) + 55.0f;
                phase += kTwoPi * freq / static_cast<float>(sr);
                sample = (std::sin(phase) * 0.7f + PseudoNoise(rng) * 0.35f) * env;
                break;
            }
            case SfxPreset::DoorCreak: {
                const float env = std::sin(u * 3.14159265f);
                const float freq = 220.0f + 95.0f * std::sin(t * 18.0f);
                phase += kTwoPi * freq / static_cast<float>(sr);
                sample = (std::sin(phase) * 0.6f + std::sin(phase * 2.0f) * 0.25f) * env * 0.65f;
                break;
            }
            case SfxPreset::Explosion: {
                const float env = std::exp(-t * 4.2f);
                sample = (PseudoNoise(rng) * 0.75f + std::sin(kTwoPi * 52.0f * t) * 0.5f) * env;
                break;
            }
            case SfxPreset::SwordWhoosh: {
                const float env = std::sin(u * 3.14159265f);
                const float freq = 520.0f - 320.0f * u;
                phase += kTwoPi * freq / static_cast<float>(sr);
                sample = (PseudoNoise(rng) * 0.55f + std::sin(phase) * 0.3f) * env;
                break;
            }
        }

        const int16_t s16 = static_cast<int16_t>(std::clamp(sample, -1.0f, 1.0f) * 28000.0f);
        pcm[i * 2] = s16;
        pcm[i * 2 + 1] = s16;
    }

    return pcm;
}

bool AudioCueLibrary::ExportSfxWav(SfxPreset preset, const std::string& outputWavPath, int sampleRate) {
    const auto samples = SynthesizeStereoSfx(preset, sampleRate);
    return AudioMixer::WriteStereoWavPcm16(outputWavPath, sampleRate, samples);
}

void AudioCueLibrary::AddSubtitleCue(SubtitleCue cue) {
    subtitles_.push_back(std::move(cue));
}

const SubtitleCue* AudioCueLibrary::GetActiveSubtitle(double timeSeconds) const {
    for (const auto& cue : subtitles_) {
        if (timeSeconds >= cue.startTimeSeconds &&
            timeSeconds < (cue.startTimeSeconds + cue.durationSeconds)) {
            return &cue;
        }
    }
    return nullptr;
}

std::vector<AudioMixClip> AudioCueLibrary::BuildVoiceoverMixClips(float gain) const {
    std::vector<AudioMixClip> clips;
    for (const auto& cue : subtitles_) {
        if (cue.wavFilePath.empty()) {
            continue;
        }
        AudioMixClip clip;
        clip.wavFilePath = cue.wavFilePath;
        clip.startTimeSeconds = cue.startTimeSeconds;
        clip.durationSeconds = cue.durationSeconds;
        clip.gain = gain;
        clips.push_back(std::move(clip));
    }
    return clips;
}

std::string AudioCueLibrary::ExportSubtitlesSrt() const {
    std::ostringstream ss;
    for (size_t i = 0; i < subtitles_.size(); ++i) {
        const auto& c = subtitles_[i];
        ss << (i + 1) << "\n"
           << FormatSrtTime(c.startTimeSeconds) << " --> "
           << FormatSrtTime(c.startTimeSeconds + c.durationSeconds) << "\n";
        if (!c.speaker.empty()) {
            ss << "[" << c.speaker << "] ";
        }
        ss << c.text << "\n\n";
    }
    return ss.str();
}

}  // namespace frameflow::audio
