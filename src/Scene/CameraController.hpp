#pragma once

#include "Core/Math.hpp"
#include "Platform/Input.hpp"
#include "Scene/Camera.hpp"

namespace frameflow::scene {

/**
 * @brief Interactive free-fly (WASD + RMB) and orbit (LMB + Scroll) controller for Camera.
 */
class CameraController {
public:
    void SetOrbitTarget(const math::Vec3& target) { orbitTarget_ = target; }
    const math::Vec3& GetOrbitTarget() const { return orbitTarget_; }

    void SetMoveSpeed(float speed) { moveSpeed_ = speed; }
    void SetLookSensitivity(float sensitivity) { lookSensitivity_ = sensitivity; }
    void SetZoomSpeed(float zoomSpeed) { zoomSpeed_ = zoomSpeed; }

    void ResetCamera(Camera& camera) const;
    void Update(Camera& camera, const platform::InputState& input, float deltaTime);

private:
    math::Vec3 orbitTarget_{0.0f, 0.0f, 0.0f};
    float moveSpeed_ = 4.5f;
    float boostMultiplier_ = 2.5f;
    float lookSensitivity_ = 0.15f;
    float zoomSpeed_ = 0.65f;
};

}  // namespace frameflow::scene
