#include "Scene/CinematicCameraRig.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::scene {

namespace {
float SmoothStep01(float t) {
    const float c = std::clamp(t, 0.0f, 1.0f);
    return c * c * (3.0f - 2.0f * c);
}
}  // namespace

void CinematicCameraRig::TriggerShake(float trauma) noexcept {
    trauma_ = std::clamp(trauma_ + std::max(0.0f, trauma), 0.0f, 1.0f);
}

void CinematicCameraRig::Evaluate(float timeSeconds, float deltaSeconds, Camera& outCamera) {
    const float dur = std::max(0.001f, config_.durationSeconds);
    const float t = SmoothStep01(timeSeconds / dur);

    math::Vec3 camPos = config_.startPos;
    switch (config_.mode) {
        case CameraRigMode::Dolly:
            camPos = math::Lerp(config_.startPos, config_.endPos, t);
            break;

        case CameraRigMode::Orbit: {
            const float angleRad = math::Radians(
                math::Lerp(config_.orbitStartDegrees, config_.orbitEndDegrees, t));
            camPos = config_.targetPos + math::Vec3(
                std::sin(angleRad) * config_.orbitRadius,
                config_.orbitHeight,
                std::cos(angleRad) * config_.orbitRadius
            );
            break;
        }

        case CameraRigMode::Crane: {
            const float h = math::Lerp(config_.craneStartHeight, config_.craneEndHeight, t);
            camPos = config_.targetPos + math::Vec3(0.0f, h, config_.craneDistance);
            break;
        }

        case CameraRigMode::HandheldLookAt:
            camPos = config_.startPos;
            break;
    }

    if (deltaSeconds > 0.0f && trauma_ > 0.0f) {
        trauma_ = std::max(0.0f, trauma_ - deltaSeconds * 1.4f);
    }

    const float shakePower = trauma_ * trauma_;
    if (shakePower > 0.0001f && config_.shakeAmplitude > 0.0f) {
        const float w = timeSeconds * config_.shakeFrequencyHz;
        const float sx = std::sin(w * 1.13f) * config_.shakeAmplitude * shakePower;
        const float sy = std::cos(w * 1.71f) * config_.shakeAmplitude * shakePower;
        const float sz = std::sin(w * 2.07f) * config_.shakeAmplitude * 0.5f * shakePower;
        camPos += math::Vec3(sx, sy, sz);
    }

    const float fov = math::Lerp(config_.fovStartDegrees, config_.fovEndDegrees, t);
    outCamera.SetPerspective(
        fov,
        outCamera.GetAspectRatio(),
        outCamera.GetNearClip(),
        outCamera.GetFarClip()
    );
    outCamera.SetPosition(camPos);
    outCamera.LookAt(config_.targetPos);
}

}  // namespace frameflow::scene
