#include "Procedural/CartoonCharacter.hpp"
#include "Animation/AnimationController.hpp"

#include <cassert>
#include <iostream>

int main() {
    frameflow::scene::Scene scene;
    const auto rig = frameflow::procedural::CartoonCharacterBuilder::SpawnIntoScene(
        scene, "Toony", {0.0f, 0.0f, 0.0f});
    assert(rig.rootId != frameflow::scene::kInvalidObjectId);
    assert(rig.skeleton.GetBoneCount() == 6);

    const auto jumpClip = frameflow::procedural::CartoonCharacterBuilder::BuildAnimationClip(
        rig, frameflow::procedural::CartoonAnimationPreset::ComedicJump, 1.6f);

    frameflow::animation::AnimationController ctrl;
    ctrl.SetClip(&jumpClip);
    ctrl.Play();
    ctrl.Update(scene, 0.4f);  // Squash anticipation

    const auto* torso = scene.FindObject(rig.torsoId);
    assert(torso != nullptr);
    (void)torso;
    assert(torso->transform.GetScale().y < 0.60f);  // Squashed vertically

    ctrl.Update(scene, 0.4f);  // Apex stretch
    assert(torso->transform.GetPosition().y > 2.0f);
    assert(torso->transform.GetScale().y > 0.80f);  // Stretched vertically

    std::cout << "[PASS] CartoonCharacterTests passed." << std::endl;
    return 0;
}
