#include "Animation/CharacterEntity.hpp"

#include <utility>

namespace frameflow::animation {

CharacterEntity::CharacterEntity(std::string name,
                                 scene::ObjectId rootId,
                                 std::unordered_map<std::string, scene::ObjectId> partIds) {
    Initialize(std::move(name), rootId, std::move(partIds));
}

void CharacterEntity::Initialize(std::string name,
                                 scene::ObjectId rootId,
                                 std::unordered_map<std::string, scene::ObjectId> partIds) {
    name_ = std::move(name);
    rootId_ = rootId;
    partIds_ = std::move(partIds);
}

void CharacterEntity::RegisterPart(const std::string& partName, scene::ObjectId objectId) {
    partIds_[partName] = objectId;
}

scene::ObjectId CharacterEntity::FindPart(const std::string& partName) const {
    const auto it = partIds_.find(partName);
    return it == partIds_.end() ? scene::kInvalidObjectId : it->second;
}

bool CharacterEntity::ApplyPresetPose(scene::Scene& scene, const std::string& poseName) {
    const CharacterPose* saved = poseLibrary_.FindPose(poseName);
    if (saved != nullptr) {
        return PoseLibrary::ApplyPoseToScene(*saved, partIds_, scene);
    }
    const CharacterPose preset = PoseLibrary::PresetPose(poseName);
    if (preset.eulerDegreesByPart.empty()) {
        return false;
    }
    poseLibrary_.SavePose(preset);
    return PoseLibrary::ApplyPoseToScene(preset, partIds_, scene);
}

void CharacterEntity::SetExpression(ExpressionPreset preset, float blendSeconds) {
    facialController_.SetTargetPreset(preset, blendSeconds);
}

void CharacterEntity::SetWaypoints(std::vector<math::Vec3> waypoints, float speed, bool loop) {
    locomotion_.SetSpeed(speed);
    locomotion_.SetWaypoints(std::move(waypoints), loop);
}

void CharacterEntity::Update(scene::Scene& scene, float deltaSeconds) {
    animationController_.Update(scene, deltaSeconds);
    facialController_.Update(deltaSeconds);
    if (rootId_ != scene::kInvalidObjectId) {
        locomotion_.Update(scene, rootId_, deltaSeconds);
    }
}

}  // namespace frameflow::animation
