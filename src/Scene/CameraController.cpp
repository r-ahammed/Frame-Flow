#include "Scene/CameraController.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::scene {

void CameraController::ResetCamera(Camera& camera) const {
    camera.SetPosition(math::Vec3(0.0f, 1.4f, 5.2f));
    camera.LookAt(orbitTarget_);
}

void CameraController::Update(Camera& camera, const platform::InputState& input, float deltaTime) {
    if (input.reset) {
        ResetCamera(camera);
        return;
    }

    // 1. Free-fly mouse look (Right Mouse Button)
    if (input.flyLookActive &&
        (input.mouseDeltaX != 0.0f || input.mouseDeltaY != 0.0f)) {
        const float newYaw = camera.GetYawDegrees() + input.mouseDeltaX * lookSensitivity_;
        const float newPitch = camera.GetPitchDegrees() - input.mouseDeltaY * lookSensitivity_;
        camera.SetYawPitch(newYaw, newPitch);
    }

    // 2. Orbit around orbitTarget_ (Left Mouse Button)
    if (input.orbitActive && !input.flyLookActive &&
        (input.mouseDeltaX != 0.0f || input.mouseDeltaY != 0.0f)) {
        const math::Vec3 offset = camera.GetPosition() - orbitTarget_;
        const float distance = std::max(0.5f, math::Length(offset));

        const float newYaw = camera.GetYawDegrees() + input.mouseDeltaX * lookSensitivity_;
        const float newPitch = std::clamp(
            camera.GetPitchDegrees() - input.mouseDeltaY * lookSensitivity_,
            -89.0f,
            89.0f
        );

        camera.SetYawPitch(newYaw, newPitch);
        const math::Vec3 newPos = orbitTarget_ - camera.GetForward() * distance;
        camera.SetPosition(newPos);
    }

    // 3. WASD + Q/E free-fly movement
    math::Vec3 moveDir(0.0f);
    if (input.forward) {
        moveDir += camera.GetForward();
    }
    if (input.backward) {
        moveDir -= camera.GetForward();
    }
    if (input.right) {
        moveDir += camera.GetRight();
    }
    if (input.left) {
        moveDir -= camera.GetRight();
    }
    if (input.up) {
        moveDir += math::Vec3(0.0f, 1.0f, 0.0f);
    }
    if (input.down) {
        moveDir -= math::Vec3(0.0f, 1.0f, 0.0f);
    }

    if (math::LengthSquared(moveDir) > math::kEpsilon * math::kEpsilon) {
        const float speed = moveSpeed_ * (input.boost ? boostMultiplier_ : 1.0f);
        const math::Vec3 delta = math::Normalize(moveDir) * (speed * deltaTime);
        camera.SetPosition(camera.GetPosition() + delta);
        orbitTarget_ += delta;
    }

    // 4. Scroll wheel dolly zoom toward orbitTarget_
    if (input.scrollDeltaY != 0.0f) {
        const math::Vec3 toCam = camera.GetPosition() - orbitTarget_;
        const float currentDist = math::Length(toCam);
        const float newDist = std::max(0.75f, currentDist - input.scrollDeltaY * zoomSpeed_);
        const math::Vec3 dir = (currentDist > math::kEpsilon) ? (toCam / currentDist) : -camera.GetForward();
        camera.SetPosition(orbitTarget_ + dir * newDist);
    }
}

}  // namespace frameflow::scene
