#include "Audio/AudioEnvelope.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::audio {

void AudioEnvelope::AddPoint(double timeSeconds, float value) {
    for (auto& pt : points_) {
        if (std::fabs(pt.timeSeconds - timeSeconds) <= 1e-5) {
            pt.value = value;
            return;
        }
    }
    points_.push_back({timeSeconds, value});
    std::sort(points_.begin(), points_.end(), [](const AudioEnvelopePoint& a, const AudioEnvelopePoint& b) {
        return a.timeSeconds < b.timeSeconds;
    });
}

float AudioEnvelope::Evaluate(double timeSeconds, float fallback) const {
    if (points_.empty()) {
        return fallback;
    }
    if (points_.size() == 1 || timeSeconds <= points_.front().timeSeconds) {
        return points_.front().value;
    }
    if (timeSeconds >= points_.back().timeSeconds) {
        return points_.back().value;
    }

    for (size_t i = 0; i + 1 < points_.size(); ++i) {
        const auto& p0 = points_[i];
        const auto& p1 = points_[i + 1];
        if (timeSeconds >= p0.timeSeconds && timeSeconds <= p1.timeSeconds) {
            const double span = p1.timeSeconds - p0.timeSeconds;
            const float t = (span > 1e-9) ? static_cast<float>((timeSeconds - p0.timeSeconds) / span) : 0.0f;
            return p0.value + (p1.value - p0.value) * std::clamp(t, 0.0f, 1.0f);
        }
    }
    return points_.back().value;
}

AudioEnvelope AudioEnvelope::BuildDialogueDucking(
    const std::vector<std::pair<double, double>>& dialogueWindows,
    float normalGain,
    float duckedGain,
    double rampSeconds
) {
    AudioEnvelope env;
    const double ramp = std::max(0.01, rampSeconds);
    for (const auto& [startSec, endSec] : dialogueWindows) {
        if (endSec <= startSec) {
            continue;
        }
        env.AddPoint(std::max(0.0, startSec - ramp), normalGain);
        env.AddPoint(startSec, duckedGain);
        env.AddPoint(endSec, duckedGain);
        env.AddPoint(endSec + ramp, normalGain);
    }
    return env;
}

}  // namespace frameflow::audio
