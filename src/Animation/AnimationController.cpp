#include "Animation/AnimationController.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::animation {

void AnimationController::SetClip(const AnimationClip* clip) {
    clip_ = clip;
    currentTime_ = 0.0f;
}

void AnimationController::Stop() {
    state_ = PlaybackState::Stopped;
    currentTime_ = 0.0f;
}

void AnimationController::SetTime(float timeSeconds) {
    const float dur = GetDuration();
    currentTime_ = (dur > 0.0f) ? std::clamp(timeSeconds, 0.0f, dur) : std::max(0.0f, timeSeconds);
}

float AnimationController::GetDuration() const {
    return (clip_ != nullptr) ? clip_->GetDuration() : 0.0f;
}

void AnimationController::Update(scene::Scene& scene, float deltaTime) {
    if (clip_ == nullptr) {
        return;
    }

    if (state_ == PlaybackState::Playing) {
        currentTime_ += deltaTime * speed_;
        const float duration = clip_->GetDuration();
        if (duration > 0.0f && currentTime_ > duration) {
            if (looping_) {
                currentTime_ = std::fmod(currentTime_, duration);
            } else {
                currentTime_ = duration;
                state_ = PlaybackState::Paused;
            }
        }
    }

    Evaluate(scene);
}

void AnimationController::Evaluate(scene::Scene& scene) const {
    if (clip_ == nullptr) {
        return;
    }

    for (const auto& track : clip_->GetTracks()) {
        scene::SceneObject* obj = scene.FindObject(track.targetObjectId);
        if (obj == nullptr) {
            continue;
        }

        if (!track.positionChannel.IsEmpty()) {
            obj->transform.SetPosition(track.positionChannel.Evaluate(currentTime_, obj->transform.GetPosition()));
        }

        if (!track.rotationChannel.IsEmpty()) {
            const math::Quat q = track.rotationChannel.Evaluate(currentTime_, math::Quat(1.0f, 0.0f, 0.0f, 0.0f));
            const math::Vec3 eulerRad = glm::eulerAngles(q);
            obj->transform.SetRotationDegrees(math::Vec3(
                math::Degrees(eulerRad.x),
                math::Degrees(eulerRad.y),
                math::Degrees(eulerRad.z)
            ));
        }

        if (!track.scaleChannel.IsEmpty()) {
            obj->transform.SetScale(track.scaleChannel.Evaluate(currentTime_, obj->transform.GetScale()));
        }
    }
}

}  // namespace frameflow::animation
