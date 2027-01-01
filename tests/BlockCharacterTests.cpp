#include "Procedural/BlockCharacter.hpp"
#include "Animation/AnimationController.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    frameflow::scene::Scene scene;
    frameflow::procedural::BlockCharacterAppearance app;
    app.name = "Steve";
    app.spawnPosition = {1.0f, 0.0f, -2.0f};

    const auto rig = frameflow::procedural::BlockCharacterBuilder::SpawnIntoScene(scene, app);
    assert(rig.rootId != frameflow::scene::kInvalidObjectId);
    assert(rig.torsoId != frameflow::scene::kInvalidObjectId);
    assert(rig.headId != frameflow::scene::kInvalidObjectId);
    assert(rig.leftArmId != frameflow::scene::kInvalidObjectId);
    assert(rig.rightArmId != frameflow::scene::kInvalidObjectId);
    assert(rig.leftLegId != frameflow::scene::kInvalidObjectId);
    assert(rig.rightLegId != frameflow::scene::kInvalidObjectId);
    assert(rig.skeleton.GetBoneCount() == 6);

    const auto walkClip = frameflow::procedural::BlockCharacterBuilder::BuildAnimationClip(
        rig, frameflow::procedural::BlockAnimationPreset::WalkCycle, 2.0f);
    assert(walkClip.GetTracks().size() == 4);
    assert(walkClip.GetDuration() >= 1.99f);

    frameflow::animation::AnimationController controller;
    controller.SetClip(&walkClip);
    controller.Play();
    controller.Update(scene, 0.5f);

    const auto* leftArm = scene.FindObject(rig.leftArmId);
    assert(leftArm != nullptr);
    const auto rotDeg = leftArm->transform.GetRotationDegrees();
    assert(std::abs(rotDeg.x) > 10.0f);
    (void)rotDeg;

    const auto waveClip = frameflow::procedural::BlockCharacterBuilder::BuildAnimationClip(
        rig, frameflow::procedural::BlockAnimationPreset::IdleWave, 1.5f);
    assert(waveClip.GetTracks().size() == 1);

    std::cout << "[PASS] BlockCharacterTests passed." << std::endl;
    return 0;
}
