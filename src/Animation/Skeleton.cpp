#include "Animation/Skeleton.hpp"

namespace frameflow::animation {

int Skeleton::AddBone(
    const std::string& name,
    int parentIndex,
    const math::Mat4& localBindTransform,
    const math::Mat4& inverseBindMatrix
) {
    Bone bone{};
    bone.name = name;
    bone.parentIndex = parentIndex;
    bone.localBindTransform = localBindTransform;
    bone.inverseBindMatrix = inverseBindMatrix;
    bones_.push_back(std::move(bone));
    return static_cast<int>(bones_.size() - 1);
}

int Skeleton::FindBoneIndex(std::string_view name) const {
    for (size_t i = 0; i < bones_.size(); ++i) {
        if (bones_[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Skeleton::ComputeBonePalette(
    const std::vector<math::Mat4>& localPoseOverrides,
    std::vector<math::Mat4>& outGlobalTransforms,
    std::vector<math::Mat4>& outFinalSkinningMatrices
) const {
    const size_t count = bones_.size();
    outGlobalTransforms.resize(count, math::IdentityMat4());
    outFinalSkinningMatrices.resize(count, math::IdentityMat4());

    for (size_t i = 0; i < count; ++i) {
        const Bone& bone = bones_[i];
        const math::Mat4& local = (i < localPoseOverrides.size()) ? localPoseOverrides[i] : bone.localBindTransform;

        if (bone.parentIndex >= 0 && static_cast<size_t>(bone.parentIndex) < i) {
            outGlobalTransforms[i] = outGlobalTransforms[static_cast<size_t>(bone.parentIndex)] * local;
        } else {
            outGlobalTransforms[i] = local;
        }

        outFinalSkinningMatrices[i] = outGlobalTransforms[i] * bone.inverseBindMatrix;
    }
}

math::Mat4 Skeleton::ComputeSocketWorldMatrix(
    const AttachmentSocket& socket,
    const std::vector<math::Mat4>& globalBoneTransforms
) {
    if (socket.boneIndex < 0 || static_cast<size_t>(socket.boneIndex) >= globalBoneTransforms.size()) {
        return math::IdentityMat4();
    }
    const math::Mat4& boneGlobal = globalBoneTransforms[static_cast<size_t>(socket.boneIndex)];
    const math::Mat4 t = math::Translate(math::IdentityMat4(), socket.localOffset);
    const math::Quat q = math::QuatFromEulerRadians(math::Vec3(
        math::Radians(socket.localRotationDegrees.x),
        math::Radians(socket.localRotationDegrees.y),
        math::Radians(socket.localRotationDegrees.z)
    ));
    return boneGlobal * t * math::ToMat4(q);
}

math::Mat4 Skeleton::ComputeLookAtBoneRotation(
    const math::Vec3& boneWorldPos,
    const math::Vec3& targetWorldPos
) {
    const math::Vec3 dir = math::Normalize(targetWorldPos - boneWorldPos);
    if (math::LengthSquared(dir) <= math::kEpsilon * math::kEpsilon) {
        return math::IdentityMat4();
    }
    const math::Vec3 up = (std::fabs(dir.y) < 0.99f) ? math::Vec3(0.0f, 1.0f, 0.0f) : math::Vec3(1.0f, 0.0f, 0.0f);
    return glm::inverse(math::LookAt(math::Vec3(0.0f), dir, up));
}

}  // namespace frameflow::animation
