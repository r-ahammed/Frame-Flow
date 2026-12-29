#include "Scene/Camera.hpp"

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
    using namespace frameflow::scene;

    Camera cam;
    cam.SetPosition(Vec3(0.0f, 0.0f, 5.0f));
    cam.LookAt(Vec3(0.0f, 0.0f, 0.0f));
    cam.SetPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);

    Expect(NearlyEqual(cam.GetForward(), Vec3(0.0f, 0.0f, -1.0f), 1e-4f), "Camera forward faces -Z");
    Expect(NearlyEqual(cam.GetRight(), Vec3(1.0f, 0.0f, 0.0f), 1e-4f), "Camera right faces +X");
    Expect(NearlyEqual(cam.GetUp(), Vec3(0.0f, 1.0f, 0.0f), 1e-4f), "Camera up faces +Y");

    const Vec4 originInView = cam.GetViewMatrix() * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(originInView, Vec4(0.0f, 0.0f, -5.0f, 1.0f), 1e-4f), "View matrix maps origin to (0,0,-5)");

    // Cached matrix address stability when unmodified
    const Mat4* firstViewPtr = &cam.GetViewMatrix();
    const Mat4* secondViewPtr = &cam.GetViewMatrix();
    Expect(firstViewPtr == secondViewPtr, "Cached view matrix pointer stays stable");

    // Pitch clamping
    cam.SetYawPitch(0.0f, 120.0f);
    Expect(NearlyEqual(cam.GetPitchDegrees(), 89.0f, 1e-4f), "Pitch clamped to +89 deg");

    // Orthographic projection test
    cam.SetOrthographic(10.0f, 2.0f, -1.0f, 10.0f);
    const Vec4 orthoCorner = cam.GetProjectionMatrix() * Vec4(10.0f, 5.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(orthoCorner.x, 1.0f, 1e-4f) && NearlyEqual(orthoCorner.y, 1.0f, 1e-4f),
           "Orthographic projection maps top-right corner to (1,1)");

    // ViewProjection composition
    Expect(NearlyEqual(cam.GetViewProjectionMatrix(), cam.GetProjectionMatrix() * cam.GetViewMatrix(), 1e-5f),
           "ViewProjection == Projection * View");

    if (gFailures > 0) {
        std::cerr << "[CameraTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[CameraTests] All camera assertions passed.\n";
    return 0;
}
