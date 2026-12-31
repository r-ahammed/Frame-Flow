#include "Animation/CharacterInteraction.hpp"
#include "Animation/CharacterLocomotion.hpp"
#include "Procedural/BlockCharacter.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    frameflow::scene::Scene scene;
    const auto rig = frameflow::procedural::BlockCharacterBuilder::SpawnIntoScene(scene);
    const auto pickaxeId = scene.CreateObject("Pickaxe");
    const auto doorId = scene.CreateObject("CabinDoor");

    frameflow::animation::CharacterInteractionSystem interactions;
    interactions.RegisterProp(pickaxeId, "Pickaxe");
    interactions.RegisterProp(doorId, "CabinDoor");

    // 1. Pickup into right arm
    assert(interactions.PickupProp(scene, pickaxeId, rig.rightArmId, {0.0f, -0.3f, 0.2f}));
    const auto* heldProp = interactions.FindProp(pickaxeId);
    assert(heldProp != nullptr && heldProp->isHeld && heldProp->holderId == rig.rightArmId);
    assert(scene.FindObject(pickaxeId)->parentId == rig.rightArmId);

    // 2. Drop back to world
    assert(interactions.DropProp(scene, pickaxeId, {2.0f, 0.0f, 1.0f}));
    assert(!heldProp->isHeld);
    assert(scene.FindObject(pickaxeId)->parentId == frameflow::scene::kInvalidObjectId);

    // 3. Toggle door open & closed
    assert(interactions.ToggleDoorOrChest(scene, doorId, 90.0f));
    assert(interactions.FindProp(doorId)->isOpen);
    assert(std::fabs(scene.FindObject(doorId)->transform.GetRotationDegrees().y - 90.0f) < 1e-3f);
    assert(interactions.ToggleDoorOrChest(scene, doorId, 90.0f));
    assert(!interactions.FindProp(doorId)->isOpen);

    // 4. CharacterLocomotion waypoint pathing & yaw steering
    frameflow::animation::CharacterLocomotion loco;
    loco.SetSpeed(5.0f);
    loco.SetGroundY(0.0f);
    loco.SetWaypoints({{5.0f, 0.0f, 0.0f}}, false);
    assert(loco.GetState() == frameflow::animation::LocomotionState::Sprint);
    for (int i = 0; i < 20; ++i) {
        loco.Update(scene, rig.rootId, 0.1f);
    }
    assert(loco.HasReachedEnd());
    assert(loco.GetState() == frameflow::animation::LocomotionState::Idle);
    assert(std::fabs(scene.FindObject(rig.rootId)->transform.GetPosition().x - 5.0f) < 1e-3f);

    std::cout << "[PASS] CharacterInteractionTests passed." << std::endl;
    return 0;
}
