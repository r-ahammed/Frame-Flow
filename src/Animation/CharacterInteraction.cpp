#include "Animation/CharacterInteraction.hpp"

namespace frameflow::animation {

void CharacterInteractionSystem::RegisterProp(scene::ObjectId objectId, std::string name) {
    if (FindMutable(objectId) != nullptr) {
        return;
    }
    InteractiveProp prop;
    prop.objectId = objectId;
    prop.name = std::move(name);
    props_.push_back(std::move(prop));
}

bool CharacterInteractionSystem::PickupProp(
    scene::Scene& scene,
    scene::ObjectId propId,
    scene::ObjectId handObjectId,
    const math::Vec3& holdOffset
) {
    auto* prop = FindMutable(propId);
    auto* propObj = scene.FindObject(propId);
    auto* handObj = scene.FindObject(handObjectId);
    if (prop == nullptr || propObj == nullptr || handObj == nullptr) {
        return false;
    }
    if (!scene.ReparentObject(propId, handObjectId)) {
        return false;
    }
    propObj->transform.SetPosition(holdOffset);
    prop->isHeld = true;
    prop->holderId = handObjectId;
    scene.UpdateWorldTransforms();
    return true;
}

bool CharacterInteractionSystem::DropProp(
    scene::Scene& scene,
    scene::ObjectId propId,
    const math::Vec3& worldDropPos
) {
    auto* prop = FindMutable(propId);
    auto* propObj = scene.FindObject(propId);
    if (prop == nullptr || propObj == nullptr) {
        return false;
    }
    if (!scene.ReparentObject(propId, scene::kInvalidObjectId)) {
        return false;
    }
    propObj->transform.SetPosition(worldDropPos);
    prop->isHeld = false;
    prop->holderId = scene::kInvalidObjectId;
    scene.UpdateWorldTransforms();
    return true;
}

bool CharacterInteractionSystem::ToggleDoorOrChest(
    scene::Scene& scene,
    scene::ObjectId propId,
    float openYawDegrees
) {
    auto* prop = FindMutable(propId);
    auto* propObj = scene.FindObject(propId);
    if (prop == nullptr || propObj == nullptr) {
        return false;
    }
    prop->isOpen = !prop->isOpen;
    auto rot = propObj->transform.GetRotationDegrees();
    rot.y = prop->isOpen ? openYawDegrees : 0.0f;
    propObj->transform.SetRotationDegrees(rot);
    scene.UpdateWorldTransforms();
    return true;
}

const InteractiveProp* CharacterInteractionSystem::FindProp(scene::ObjectId propId) const {
    for (const auto& p : props_) {
        if (p.objectId == propId) {
            return &p;
        }
    }
    return nullptr;
}

InteractiveProp* CharacterInteractionSystem::FindMutable(scene::ObjectId propId) {
    for (auto& p : props_) {
        if (p.objectId == propId) {
            return &p;
        }
    }
    return nullptr;
}

}  // namespace frameflow::animation
