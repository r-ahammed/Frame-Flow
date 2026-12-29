#include "Animation/AnimationController.hpp"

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
    using namespace frameflow::animation;
    using namespace frameflow::math;
    using namespace frameflow::scene;

    // 1. Keyframe channels & interpolation modes
    AnimationChannel<Vec3> posChan;
    posChan.SetKeyframe(0.0f, Vec3(0.0f, 0.0f, 0.0f), InterpolationMode::Linear);
    posChan.SetKeyframe(2.0f, Vec3(10.0f, 0.0f, 0.0f), InterpolationMode::Linear);

    Expect(NearlyEqual(posChan.Evaluate(1.0f, Vec3(0.0f)), Vec3(5.0f, 0.0f, 0.0f), 1e-4f),
           "Linear position interpolation at midpoint");

    AnimationChannel<Vec3> stepChan;
    stepChan.SetKeyframe(0.0f, Vec3(1.0f), InterpolationMode::Step);
    stepChan.SetKeyframe(1.0f, Vec3(5.0f), InterpolationMode::Step);
    Expect(NearlyEqual(stepChan.Evaluate(0.99f, Vec3(0.0f)), Vec3(1.0f), 1e-4f),
           "Step interpolation holds start value until next keyframe");

    // 2. Quaternion SLERP rotation channel
    AnimationChannel<Quat> rotChan;
    rotChan.SetKeyframe(0.0f, QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), 0.0f));
    rotChan.SetKeyframe(1.0f, QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), Radians(90.0f)));
    const Quat midQ = rotChan.Evaluate(0.5f, Quat(1.0f, 0.0f, 0.0f, 0.0f));
    const Quat expected45 = QuatFromAxisAngle(Vec3(0.0f, 1.0f, 0.0f), Radians(45.0f));
    Expect(NearlyEqual(midQ, expected45, 1e-4f), "Quaternion SLERP channel at t=0.5 matches 45 deg");

    // 3. AnimationClip + AnimationController driving a SceneObject
    Scene scene;
    const ObjectId cubeId = scene.CreateObject("AnimatedCube");

    AnimationClip clip("TestClip");
    auto& track = clip.AddTrack(cubeId, "AnimatedCube");
    track.positionChannel.SetKeyframe(0.0f, Vec3(0.0f, 0.0f, 0.0f));
    track.positionChannel.SetKeyframe(2.0f, Vec3(4.0f, 2.0f, 0.0f));
    track.scaleChannel.SetKeyframe(0.0f, Vec3(1.0f));
    track.scaleChannel.SetKeyframe(2.0f, Vec3(3.0f));

    AnimationController controller;
    controller.SetClip(&clip);
    controller.SetLooping(true);
    controller.Play();
    controller.Update(scene, 1.0f);

    const SceneObject* cube = scene.FindObject(cubeId);
    Expect(NearlyEqual(cube->transform.GetPosition(), Vec3(2.0f, 1.0f, 0.0f), 1e-4f),
           "AnimationController updates object position at t=1.0");
    Expect(NearlyEqual(cube->transform.GetScale(), Vec3(2.0f), 1e-4f),
           "AnimationController updates object scale at t=1.0");

    // Looping wrap-around test
    controller.Update(scene, 1.5f);  // t = 2.5 -> wraps to 0.5
    Expect(NearlyEqual(controller.GetTime(), 0.5f, 1e-4f), "Looping wraps time cleanly");

    if (gFailures > 0) {
        std::cerr << "[AnimationTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[AnimationTests] All animation assertions passed.\n";
    return 0;
}
