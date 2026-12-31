#include "Animation/PoseLibrary.hpp"

namespace frameflow::animation {

namespace {
std::string SwapSidePrefix(const std::string& partName) {
    if (partName.rfind("Left", 0) == 0) {
        return "Right" + partName.substr(4);
    }
    if (partName.rfind("Right", 0) == 0) {
        return "Left" + partName.substr(5);
    }
    return partName;
}
}  // namespace

void PoseLibrary::SavePose(CharacterPose pose) {
    for (auto& existing : poses_) {
        if (existing.name == pose.name) {
            existing = std::move(pose);
            return;
        }
    }
    poses_.push_back(std::move(pose));
}

const CharacterPose* PoseLibrary::FindPose(const std::string& name) const {
    for (const auto& p : poses_) {
        if (p.name == name) {
            return &p;
        }
    }
    return nullptr;
}

CharacterPose PoseLibrary::MirrorLeftRight(const CharacterPose& pose, const std::string& mirroredName) {
    CharacterPose out;
    out.name = mirroredName.empty() ? (pose.name + "_Mirrored") : mirroredName;
    for (const auto& [part, deg] : pose.eulerDegreesByPart) {
        const std::string swapped = SwapSidePrefix(part);
        out.eulerDegreesByPart[swapped] = math::Vec3(deg.x, -deg.y, -deg.z);
    }
    return out;
}

bool PoseLibrary::ApplyPoseToScene(
    const CharacterPose& pose,
    const std::unordered_map<std::string, scene::ObjectId>& partIds,
    scene::Scene& scene
) {
    bool appliedAny = false;
    for (const auto& [part, deg] : pose.eulerDegreesByPart) {
        const auto it = partIds.find(part);
        if (it == partIds.end()) {
            continue;
        }
        if (auto* obj = scene.FindObject(it->second)) {
            obj->transform.SetRotationDegrees(deg);
            appliedAny = true;
        }
    }
    if (appliedAny) {
        scene.UpdateWorldTransforms();
    }
    return appliedAny;
}

void PoseLibrary::KeyframePose(
    const CharacterPose& pose,
    const std::unordered_map<std::string, scene::ObjectId>& partIds,
    float timeSeconds,
    AnimationClip& outClip
) {
    for (const auto& [part, deg] : pose.eulerDegreesByPart) {
        const auto it = partIds.find(part);
        if (it == partIds.end() || it->second == scene::kInvalidObjectId) {
            continue;
        }
        auto& track = outClip.AddTrack(it->second, part);
        track.rotationChannel.SetKeyframe(
            timeSeconds,
            math::QuatFromEulerRadians({math::Radians(deg.x), math::Radians(deg.y), math::Radians(deg.z)})
        );
    }
}

CharacterPose PoseLibrary::PresetPose(const std::string& presetName) {
    CharacterPose p;
    p.name = presetName;
    if (presetName == "Wave") {
        p.eulerDegreesByPart["RightArm"] = {-135.0f, 0.0f, 18.0f};
        p.eulerDegreesByPart["Head"] = {-6.0f, 8.0f, 0.0f};
    } else if (presetName == "CombatReady") {
        p.eulerDegreesByPart["LeftArm"] = {-55.0f, 15.0f, 0.0f};
        p.eulerDegreesByPart["RightArm"] = {-75.0f, -15.0f, 0.0f};
        p.eulerDegreesByPart["LeftLeg"] = {-18.0f, 0.0f, 0.0f};
        p.eulerDegreesByPart["RightLeg"] = {22.0f, 0.0f, 0.0f};
    } else if (presetName == "Crouch") {
        p.eulerDegreesByPart["Torso"] = {22.0f, 0.0f, 0.0f};
        p.eulerDegreesByPart["LeftLeg"] = {-45.0f, 0.0f, 0.0f};
        p.eulerDegreesByPart["RightLeg"] = {-45.0f, 0.0f, 0.0f};
    } else {
        p.eulerDegreesByPart["Torso"] = {0.0f, 0.0f, 0.0f};
        p.eulerDegreesByPart["LeftArm"] = {0.0f, 0.0f, 0.0f};
        p.eulerDegreesByPart["RightArm"] = {0.0f, 0.0f, 0.0f};
    }
    return p;
}

}  // namespace frameflow::animation
