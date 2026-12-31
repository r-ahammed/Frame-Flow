#pragma once

#include "Core/Math.hpp"
#include "Scene/Camera.hpp"

namespace frameflow::scene {

enum class CameraRigMode {
    Dolly = 0,
    Orbit,
    Crane,
    HandheldLookAt
};

struct CameraRigConfig {
    CameraRigMode mode = CameraRigMode::Dolly;
    math::Vec3 startPos{0.0f, 2.0f, 8.0f};
    math::Vec3 endPos{0.0f, 2.0f, 3.0f};
    math::Vec3 targetPos{0.0f, 1.0f, 0.0f};

    float orbitRadius = 6.0f;
    float orbitHeight = 2.5f;
    float orbitStartDegrees = 0.0f;
    float orbitEndDegrees = 90.0f;

    float craneStartHeight = 1.5f;
    float craneEndHeight = 6.5f;
    float craneDistance = 6.0f;

    float durationSeconds = 4.0f;
    float fovStartDegrees = 45.0f;
    float fovEndDegrees = 45.0f;

    float shakeAmplitude = 0.08f;
    float shakeFrequencyHz = 14.0f;
};

/**
 * @brief Procedural cinematic camera rig supporting Dolly, Orbit, Crane,
 *        Look-At tracking, FOV ramps, and damped handheld trauma shake.
 */
class CinematicCameraRig {
public:
    void SetConfig(const CameraRigConfig& config) noexcept { config_ = config; }
    const CameraRigConfig& GetConfig() const noexcept { return config_; }

    void TriggerShake(float trauma = 1.0f) noexcept;
    float GetTrauma() const noexcept { return trauma_; }

    void Evaluate(float timeSeconds, float deltaSeconds, Camera& outCamera);

private:
    CameraRigConfig config_{};
    float trauma_ = 0.0f;
};

}  // namespace frameflow::scene
