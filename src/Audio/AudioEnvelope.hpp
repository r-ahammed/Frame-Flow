#pragma once

#include <utility>
#include <vector>

namespace frameflow::audio {

struct AudioEnvelopePoint {
    double timeSeconds = 0.0;
    float value = 1.0f;
};

/**
 * @brief Keyframed scalar automation curve for audio gain, panning, and
 *        automatic music ducking beneath dialogue windows.
 */
class AudioEnvelope {
public:
    void AddPoint(double timeSeconds, float value);
    void Clear() { points_.clear(); }
    bool IsEmpty() const noexcept { return points_.empty(); }
    const std::vector<AudioEnvelopePoint>& GetPoints() const noexcept { return points_; }

    float Evaluate(double timeSeconds, float fallback = 1.0f) const;

    static AudioEnvelope BuildDialogueDucking(
        const std::vector<std::pair<double, double>>& dialogueWindows,
        float normalGain = 1.0f,
        float duckedGain = 0.25f,
        double rampSeconds = 0.2
    );

private:
    std::vector<AudioEnvelopePoint> points_;
};

}  // namespace frameflow::audio
