#include "Animation/FacialExpression.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::animation {

namespace {
float LerpFloat(float a, float b, float t) {
    return a + (b - a) * std::clamp(t, 0.0f, 1.0f);
}

math::Quat EulerDeg(float xDeg, float yDeg, float zDeg) {
    return math::QuatFromEulerRadians({
        math::Radians(xDeg),
        math::Radians(yDeg),
        math::Radians(zDeg)
    });
}
}  // namespace

FacialBlendWeights FacialExpressionController::WeightsForPreset(ExpressionPreset preset) {
    switch (preset) {
        case ExpressionPreset::Neutral:   return {1.0f, 1.0f, 0.0f, 0.0f, 0.0f};
        case ExpressionPreset::Happy:     return {0.85f, 0.85f, 0.35f, 0.25f, 0.9f};
        case ExpressionPreset::Angry:     return {0.75f, 0.75f, -0.9f, 0.20f, -0.6f};
        case ExpressionPreset::Surprised: return {1.0f, 1.0f, 0.95f, 0.85f, 0.0f};
        case ExpressionPreset::Sad:       return {0.70f, 0.70f, 0.55f, 0.10f, -0.75f};
        case ExpressionPreset::Blink:     return {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
        case ExpressionPreset::Speaking:  return {1.0f, 1.0f, 0.15f, 0.55f, 0.25f};
    }
    return {};
}

void FacialExpressionController::SetTargetPreset(ExpressionPreset preset, float blendSeconds) {
    targetPreset_ = preset;
    start_ = current_;
    target_ = WeightsForPreset(preset);
    blendDuration_ = std::max(0.001f, blendSeconds);
    blendElapsed_ = 0.0f;
}

void FacialExpressionController::SetAutoBlink(bool enabled, float intervalSeconds) {
    autoBlink_ = enabled;
    blinkInterval_ = std::max(0.5f, intervalSeconds);
}

void FacialExpressionController::Update(float deltaSeconds) {
    if (deltaSeconds <= 0.0f) {
        return;
    }

    blendElapsed_ = std::min(blendDuration_, blendElapsed_ + deltaSeconds);
    const float t = blendElapsed_ / blendDuration_;

    current_.eyeOpenLeft = LerpFloat(start_.eyeOpenLeft, target_.eyeOpenLeft, t);
    current_.eyeOpenRight = LerpFloat(start_.eyeOpenRight, target_.eyeOpenRight, t);
    current_.browTilt = LerpFloat(start_.browTilt, target_.browTilt, t);
    current_.mouthOpen = LerpFloat(start_.mouthOpen, target_.mouthOpen, t);
    current_.mouthSmile = LerpFloat(start_.mouthSmile, target_.mouthSmile, t);

    if (autoBlink_ && targetPreset_ != ExpressionPreset::Blink) {
        blinkTimer_ += deltaSeconds;
        if (blinkTimer_ >= blinkInterval_) {
            blinkTimer_ = 0.0f;
            blinkPulse_ = 0.16f;
        }
        if (blinkPulse_ > 0.0f) {
            blinkPulse_ = std::max(0.0f, blinkPulse_ - deltaSeconds);
            const float blinkFactor = std::sin((blinkPulse_ / 0.16f) * math::kPi);
            current_.eyeOpenLeft *= (1.0f - blinkFactor);
            current_.eyeOpenRight *= (1.0f - blinkFactor);
        }
    }
}

AnimationClip StylizedActionBuilder::BuildActionClip(
    scene::ObjectId targetId,
    const std::string& targetName,
    StylizedActionType action,
    const math::Vec3& originPos,
    float durationSeconds
) {
    const float dur = std::max(0.2f, durationSeconds);
    const char* name = "Action";
    switch (action) {
        case StylizedActionType::Dash: name = "StylizedDash"; break;
        case StylizedActionType::JumpArc: name = "StylizedJumpArc"; break;
        case StylizedActionType::HitStopShake: name = "StylizedHitStop"; break;
        case StylizedActionType::SwordSlash: name = "StylizedSwordSlash"; break;
    }

    AnimationClip clip(name);
    auto& track = clip.AddTrack(targetId, targetName);

    switch (action) {
        case StylizedActionType::Dash:
            track.positionChannel.SetKeyframe(0.0f, originPos, InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur * 0.20f, originPos + math::Vec3(0.0f, 0.0f, 0.35f), InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur * 0.55f, originPos + math::Vec3(0.0f, 0.0f, -3.5f), InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur, originPos + math::Vec3(0.0f, 0.0f, -3.2f), InterpolationMode::EaseInOut);

            track.scaleChannel.SetKeyframe(0.0f, math::Vec3(1.0f), InterpolationMode::EaseInOut);
            track.scaleChannel.SetKeyframe(dur * 0.35f, math::Vec3(0.85f, 0.90f, 1.35f), InterpolationMode::EaseInOut);
            track.scaleChannel.SetKeyframe(dur, math::Vec3(1.0f), InterpolationMode::EaseInOut);
            break;

        case StylizedActionType::JumpArc:
            track.positionChannel.SetKeyframe(0.0f, originPos, InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur * 0.15f, originPos + math::Vec3(0.0f, -0.1f, 0.0f), InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur * 0.50f, originPos + math::Vec3(0.0f, 2.2f, -1.2f), InterpolationMode::EaseInOut);
            track.positionChannel.SetKeyframe(dur, originPos + math::Vec3(0.0f, 0.0f, -2.4f), InterpolationMode::EaseInOut);

            track.scaleChannel.SetKeyframe(0.0f, math::Vec3(1.0f), InterpolationMode::EaseInOut);
            track.scaleChannel.SetKeyframe(dur * 0.15f, math::Vec3(1.18f, 0.78f, 1.18f), InterpolationMode::EaseInOut);
            track.scaleChannel.SetKeyframe(dur * 0.50f, math::Vec3(0.88f, 1.22f, 0.88f), InterpolationMode::EaseInOut);
            track.scaleChannel.SetKeyframe(dur, math::Vec3(1.0f), InterpolationMode::EaseInOut);
            break;

        case StylizedActionType::HitStopShake:
            track.positionChannel.SetKeyframe(0.0f, originPos, InterpolationMode::Step);
            track.positionChannel.SetKeyframe(dur * 0.25f, originPos + math::Vec3(0.14f, 0.05f, 0.0f), InterpolationMode::Step);
            track.positionChannel.SetKeyframe(dur * 0.50f, originPos + math::Vec3(-0.14f, -0.04f, 0.0f), InterpolationMode::Step);
            track.positionChannel.SetKeyframe(dur * 0.75f, originPos + math::Vec3(0.08f, 0.02f, 0.0f), InterpolationMode::Step);
            track.positionChannel.SetKeyframe(dur, originPos, InterpolationMode::Linear);
            break;

        case StylizedActionType::SwordSlash:
            track.rotationChannel.SetKeyframe(0.0f, EulerDeg(0.0f, -45.0f, 0.0f), InterpolationMode::EaseInOut);
            track.rotationChannel.SetKeyframe(dur * 0.30f, EulerDeg(-15.0f, -95.0f, -20.0f), InterpolationMode::EaseInOut);
            track.rotationChannel.SetKeyframe(dur * 0.60f, EulerDeg(10.0f, 75.0f, 25.0f), InterpolationMode::EaseInOut);
            track.rotationChannel.SetKeyframe(dur, EulerDeg(0.0f, 0.0f, 0.0f), InterpolationMode::EaseInOut);
            break;
    }

    return clip;
}

void FacialAnimationTrack::AddKeyframe(float timeSeconds, ExpressionPreset preset) {
    for (auto& kf : keyframes_) {
        if (std::fabs(kf.timeSeconds - timeSeconds) <= 1e-4f) {
            kf.preset = preset;
            return;
        }
    }
    keyframes_.push_back({timeSeconds, preset});
    std::sort(keyframes_.begin(), keyframes_.end(), [](const FacialKeyframe& a, const FacialKeyframe& b) {
        return a.timeSeconds < b.timeSeconds;
    });
}

void FacialAnimationTrack::AddDialogueWindow(
    float startSeconds,
    float endSeconds,
    ExpressionPreset emotionDuringSpeech
) {
    if (endSeconds <= startSeconds) {
        return;
    }
    AddKeyframe(startSeconds, emotionDuringSpeech);
    AddKeyframe(endSeconds, ExpressionPreset::Neutral);
}

FacialBlendWeights FacialAnimationTrack::EvaluateAt(float timeSeconds, float syllableHz) const {
    if (keyframes_.empty()) {
        return FacialExpressionController::WeightsForPreset(ExpressionPreset::Neutral);
    }

    ExpressionPreset active = keyframes_.front().preset;
    for (const auto& kf : keyframes_) {
        if (timeSeconds >= kf.timeSeconds) {
            active = kf.preset;
        } else {
            break;
        }
    }

    FacialBlendWeights w = FacialExpressionController::WeightsForPreset(active);
    if (active == ExpressionPreset::Speaking) {
        const float pulse = std::fabs(std::sin(timeSeconds * math::kPi * std::max(1.0f, syllableHz)));
        w.mouthOpen = std::clamp(0.15f + 0.75f * pulse, 0.0f, 1.0f);
    }
    return w;
}

}  // namespace frameflow::animation
