#pragma once

#include "Animation/Animation.hpp"
#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace frameflow::animation {

struct CharacterPose {
    std::string name;
    std::unordered_map<std::string, math::Vec3> eulerDegreesByPart;
};

/**
 * @brief Saves, mirrors (Left<->Right), applies, and keyframes named character poses.
 */
class PoseLibrary {
public:
    void SavePose(CharacterPose pose);
    const CharacterPose* FindPose(const std::string& name) const;
    const std::vector<CharacterPose>& GetPoses() const noexcept { return poses_; }
    void Clear() { poses_.clear(); }

    static CharacterPose MirrorLeftRight(const CharacterPose& pose, const std::string& mirroredName = "");
    static bool ApplyPoseToScene(
        const CharacterPose& pose,
        const std::unordered_map<std::string, scene::ObjectId>& partIds,
        scene::Scene& scene
    );
    static void KeyframePose(
        const CharacterPose& pose,
        const std::unordered_map<std::string, scene::ObjectId>& partIds,
        float timeSeconds,
        AnimationClip& outClip
    );
    static CharacterPose PresetPose(const std::string& presetName);

private:
    std::vector<CharacterPose> poses_;
};

}  // namespace frameflow::animation
