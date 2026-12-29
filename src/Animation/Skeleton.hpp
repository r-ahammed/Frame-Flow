#pragma once

#include "Core/Math.hpp"
#include "Scene/SceneObject.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace frameflow::animation {

struct Bone {
    std::string name;
    int parentIndex = -1;
    math::Mat4 localBindTransform{1.0f};
    math::Mat4 inverseBindMatrix{1.0f};
};

struct AttachmentSocket {
    std::string name;
    int boneIndex = -1;
    math::Vec3 localOffset{0.0f};
    math::Vec3 localRotationDegrees{0.0f};
};

struct TwoBoneIKResult {
    math::Vec3 midJointPos{0.0f};
    math::Vec3 endJointPos{0.0f};
    math::Mat4 upperRotation{1.0f};
    math::Mat4 lowerRotation{1.0f};
    bool targetReachable = true;
};

/**
 * @brief Hierarchical bone skeleton computing skinning bone palettes from local poses.
 */
class Skeleton {
public:
    int AddBone(
        const std::string& name,
        int parentIndex,
        const math::Mat4& localBindTransform,
        const math::Mat4& inverseBindMatrix
    );

    int FindBoneIndex(std::string_view name) const;
    size_t GetBoneCount() const { return bones_.size(); }
    const std::vector<Bone>& GetBones() const { return bones_; }

    /**
     * @brief Computes global transforms and final skinning matrices (global * inverseBind).
     *        Reuses caller-provided buffers to avoid per-frame heap allocations.
     */
    void ComputeBonePalette(
        const std::vector<math::Mat4>& localPoseOverrides,
        std::vector<math::Mat4>& outGlobalTransforms,
        std::vector<math::Mat4>& outFinalSkinningMatrices
    ) const;

    static math::Mat4 ComputeSocketWorldMatrix(
        const AttachmentSocket& socket,
        const std::vector<math::Mat4>& globalBoneTransforms
    );

    static math::Mat4 ComputeLookAtBoneRotation(
        const math::Vec3& boneWorldPos,
        const math::Vec3& targetWorldPos
    );

    static TwoBoneIKResult SolveTwoBoneIK(
        const math::Vec3& rootPos,
        const math::Vec3& targetPos,
        const math::Vec3& polePos,
        float upperLength,
        float lowerLength
    );

private:
    std::vector<Bone> bones_;
};

struct Character {
    std::string name;
    scene::ObjectId rootObjectId = scene::kInvalidObjectId;
    Skeleton skeleton;
    std::vector<math::Mat4> localPoses;
};

}  // namespace frameflow::animation
