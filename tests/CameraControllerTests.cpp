#include "Scene/CameraController.hpp"

#include <iostream>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::math;
    using namespace frameflow::platform;
    using namespace frameflow::scene;

    Camera cam;
    CameraController controller;
    controller.SetOrbitTarget(Vec3(0.0f));
    controller.ResetCamera(cam);

    const Vec3 initialPos = cam.GetPosition();

    // 1. Free-fly forward movement (W)
    InputState flyForward{};
    flyForward.forward = true;
    controller.Update(cam, flyForward, 1.0f);
    Expect(cam.GetPosition().z < initialPos.z, "WASD forward moves camera along forward vector");

    // 2. Scroll zoom in
    controller.ResetCamera(cam);
    const float distBeforeZoom = Length(cam.GetPosition() - controller.GetOrbitTarget());
    InputState scrollIn{};
    scrollIn.scrollDeltaY = 2.0f;
    controller.Update(cam, scrollIn, 0.016f);
    const float distAfterZoom = Length(cam.GetPosition() - controller.GetOrbitTarget());
    Expect(distAfterZoom < distBeforeZoom, "Positive scroll zooms closer to orbit target");

    // 3. Orbit preserves distance while changing position
    const float distBeforeOrbit = Length(cam.GetPosition() - controller.GetOrbitTarget());
    const Vec3 posBeforeOrbit = cam.GetPosition();
    InputState orbitDrag{};
    orbitDrag.orbitActive = true;
    orbitDrag.mouseDeltaX = 120.0f;
    controller.Update(cam, orbitDrag, 0.016f);
    const float distAfterOrbit = Length(cam.GetPosition() - controller.GetOrbitTarget());
    Expect(NearlyEqual(distBeforeOrbit, distAfterOrbit, 1e-3f), "Orbit preserves distance to target");
    Expect(!NearlyEqual(cam.GetPosition(), posBeforeOrbit, 1e-2f), "Orbit updates camera position");

    if (gFailures > 0) {
        std::cerr << "[CameraControllerTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[CameraControllerTests] All camera controller assertions passed.\n";
    return 0;
}
