#pragma once

#include "Animation/AnimationController.hpp"
#include "Animation/CharacterLocomotion.hpp"
#include "Animation/FacialExpression.hpp"
#include "Animation/PoseLibrary.hpp"
#include "Animation/Skeleton.hpp"
#include "Scene/Scene.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace frameflow::animation {

/**
 * @brief High-level character entity uniting scene hierarchy root, named parts,
 *        skeleton rig, animation controller, facial expressions, pose library, and locomotion.
 */
class CharacterEntity {
public:
    CharacterEntity() = default;
    CharacterEntity(std::string name,
                    scene::ObjectId rootId,
                    std::unordered_map<std::string, scene::ObjectId> partIds = {});

    void Initialize(std::string name,
                    scene::ObjectId rootId,
                    std::unordered_map<std::string, scene::ObjectId> partIds = {});

    void RegisterPart(const std::string& partName, scene::ObjectId objectId);
    scene::ObjectId FindPart(const std::string& partName) const;

    bool ApplyPresetPose(scene::Scene& scene, const std::string& poseName);
    void SetExpression(ExpressionPreset preset, float blendSeconds = 0.2f);
    void SetWaypoints(std::vector<math::Vec3> waypoints, float speed = 2.4f, bool loop = false);

    void Update(scene::Scene& scene, float deltaSeconds);

    const std::string& GetName() const noexcept { return name_; }
    scene::ObjectId GetRootId() const noexcept { return rootId_; }
    const std::unordered_map<std::string, scene::ObjectId>& GetPartIds() const noexcept { return partIds_; }

    Skeleton& GetSkeleton() noexcept { return skeleton_; }
    const Skeleton& GetSkeleton() const noexcept { return skeleton_; }

    AnimationController& GetAnimationController() noexcept { return animationController_; }
    const AnimationController& GetAnimationController() const noexcept { return animationController_; }

    FacialExpressionController& GetFacialController() noexcept { return facialController_; }
    const FacialExpressionController& GetFacialController() const noexcept { return facialController_; }

    PoseLibrary& GetPoseLibrary() noexcept { return poseLibrary_; }
    const PoseLibrary& GetPoseLibrary() const noexcept { return poseLibrary_; }

    CharacterLocomotion& GetLocomotion() noexcept { return locomotion_; }
    const CharacterLocomotion& GetLocomotion() const noexcept { return locomotion_; }

private:
    std::string name_{"Character"};
    scene::ObjectId rootId_ = scene::kInvalidObjectId;
    std::unordered_map<std::string, scene::ObjectId> partIds_;
    Skeleton skeleton_;
    AnimationController animationController_;
    FacialExpressionController facialController_;
    PoseLibrary poseLibrary_;
    CharacterLocomotion locomotion_;
};

}  // namespace frameflow::animation
