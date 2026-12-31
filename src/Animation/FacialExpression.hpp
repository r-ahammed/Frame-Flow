#pragma once

#include "Animation/Animation.hpp"
#include "Core/Math.hpp"
#include "Scene/SceneObject.hpp"

#include <string>

namespace frameflow::animation {

enum class ExpressionPreset {
    Neutral = 0,
    Happy,
    Angry,
    Surprised,
    Sad,
    Blink,
    Speaking
};

struct FacialBlendWeights {
    float eyeOpenLeft = 1.0f;
    float eyeOpenRight = 1.0f;
    float browTilt = 0.0f;    // -1 furrowed, +1 raised
    float mouthOpen = 0.0f;   // 0 closed, 1 wide open
    float mouthSmile = 0.0f;  // -1 frown, +1 smile
};

/**
 * @brief Smoothly blends facial expression weights and drives automatic eye blinks.
 */
class FacialExpressionController {
public:
    void SetTargetPreset(ExpressionPreset preset, float blendSeconds = 0.2f);
    void SetAutoBlink(bool enabled, float intervalSeconds = 3.5f);
    void Update(float deltaSeconds);

    const FacialBlendWeights& GetCurrentWeights() const noexcept { return current_; }
    ExpressionPreset GetTargetPreset() const noexcept { return targetPreset_; }

    static FacialBlendWeights WeightsForPreset(ExpressionPreset preset);

private:
    ExpressionPreset targetPreset_ = ExpressionPreset::Neutral;
    FacialBlendWeights start_{};
    FacialBlendWeights target_{};
    FacialBlendWeights current_{};
    float blendDuration_ = 0.2f;
    float blendElapsed_ = 0.2f;

    bool autoBlink_ = true;
    float blinkInterval_ = 3.5f;
    float blinkTimer_ = 0.0f;
    float blinkPulse_ = 0.0f;
};

struct FacialKeyframe {
    float timeSeconds = 0.0f;
    ExpressionPreset preset = ExpressionPreset::Neutral;
};

/**
 * @brief Timed facial expression & dialogue lip-sync track for timeline scrubbing.
 */
class FacialAnimationTrack {
public:
    void AddKeyframe(float timeSeconds, ExpressionPreset preset);
    void AddDialogueWindow(float startSeconds, float endSeconds, ExpressionPreset emotionDuringSpeech = ExpressionPreset::Speaking);
    FacialBlendWeights EvaluateAt(float timeSeconds, float syllableHz = 6.0f) const;
    const std::vector<FacialKeyframe>& GetKeyframes() const noexcept { return keyframes_; }
    void Clear() { keyframes_.clear(); }

private:
    std::vector<FacialKeyframe> keyframes_;
};

enum class StylizedActionType {
    Dash = 0,
    JumpArc,
    HitStopShake,
    SwordSlash
};

/**
 * @brief Generates stylized anime/cartoon keyframed action clips with snappy
 *        anticipation, overshoot, and squash-and-stretch.
 */
class StylizedActionBuilder {
public:
    static AnimationClip BuildActionClip(
        scene::ObjectId targetId,
        const std::string& targetName,
        StylizedActionType action,
        const math::Vec3& originPos,
        float durationSeconds = 1.0f
    );
};

}  // namespace frameflow::animation
