#include "Scene/CinematicCameraRig.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace frameflow::scene;
    using namespace frameflow::math;

    Camera cam;
    CinematicCameraRig rig;

    // 1. Dolly + FOV zoom
    CameraRigConfig dollyCfg;
    dollyCfg.mode = CameraRigMode::Dolly;
    dollyCfg.startPos = {0.0f, 2.0f, 10.0f};
    dollyCfg.endPos = {0.0f, 2.0f, 4.0f};
    dollyCfg.targetPos = {0.0f, 1.0f, 0.0f};
    dollyCfg.durationSeconds = 2.0f;
    dollyCfg.fovStartDegrees = 50.0f;
    dollyCfg.fovEndDegrees = 35.0f;
    rig.SetConfig(dollyCfg);

    rig.Evaluate(0.0f, 0.0f, cam);
    assert(NearlyEqual(cam.GetPosition(), dollyCfg.startPos, 1e-3f));
    assert(std::fabs(cam.GetFovDegrees() - 50.0f) < 1e-3f);

    rig.Evaluate(2.0f, 0.0f, cam);
    assert(NearlyEqual(cam.GetPosition(), dollyCfg.endPos, 1e-3f));
    assert(std::fabs(cam.GetFovDegrees() - 35.0f) < 1e-3f);

    // 2. Orbit radius preservation
    CameraRigConfig orbitCfg;
    orbitCfg.mode = CameraRigMode::Orbit;
    orbitCfg.targetPos = {0.0f, 0.0f, 0.0f};
    orbitCfg.orbitRadius = 5.0f;
    orbitCfg.orbitHeight = 2.0f;
    orbitCfg.orbitStartDegrees = 0.0f;
    orbitCfg.orbitEndDegrees = 90.0f;
    orbitCfg.durationSeconds = 1.0f;
    rig.SetConfig(orbitCfg);

    rig.Evaluate(1.0f, 0.0f, cam);
    assert(NearlyEqual(cam.GetPosition(), Vec3(5.0f, 2.0f, 0.0f), 1e-3f));

    // 3. Damped trauma shake
    rig.TriggerShake(1.0f);
    assert(rig.GetTrauma() > 0.99f);
    rig.Evaluate(0.15f, 0.5f, cam);
    assert(rig.GetTrauma() < 0.5f);

    std::cout << "[PASS] CinematicCameraTests passed." << std::endl;
    return 0;
}
