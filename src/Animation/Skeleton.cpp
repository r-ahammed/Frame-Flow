#include "Animation/Skeleton.hpp"

#include <algorithm>
#include <cmath>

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

TwoBoneIKResult Skeleton::SolveTwoBoneIK(
    const math::Vec3& rootPos,
    const math::Vec3& targetPos,
    const math::Vec3& polePos,
    float upperLength,
    float lowerLength
) {
    TwoBoneIKResult result{};
    const float l1 = std::max(0.001f, upperLength);
    const float l2 = std::max(0.001f, lowerLength);

    const math::Vec3 toTarget = targetPos - rootPos;
    const float rawDist = math::Length(toTarget);
    const float minReach = std::fabs(l1 - l2) + 0.001f;
    const float maxReach = (l1 + l2) - 0.001f;

    result.targetReachable = (rawDist >= std::fabs(l1 - l2) && rawDist <= (l1 + l2));
    const float dist = std::clamp(rawDist, minReach, std::max(minReach, maxReach));

    const math::Vec3 dir = (rawDist > math::kEpsilon)
        ? (toTarget / rawDist)
        : math::Vec3(0.0f, -1.0f, 0.0f);

    const math::Vec3 toPole = polePos - rootPos;
    math::Vec3 poleOrtho = toPole - dir * math::Dot(toPole, dir);
    if (math::LengthSquared(poleOrtho) <= math::kEpsilon * math::kEpsilon) {
        const math::Vec3 fallback = (std::fabs(dir.y) < 0.99f)
            ? math::Vec3(0.0f, 1.0f, 0.0f)
            : math::Vec3(1.0f, 0.0f, 0.0f);
        poleOrtho = fallback - dir * math::Dot(fallback, dir);
    }
    const math::Vec3 bendDir = math::Normalize(poleOrtho);

    const float cosAlpha = std::clamp(
        (l1 * l1 + dist * dist - l2 * l2) / (2.0f * l1 * dist),
        -1.0f,
        1.0f
    );
    const float sinAlpha = std::sqrt(std::max(0.0f, 1.0f - cosAlpha * cosAlpha));

    result.midJointPos = rootPos + (dir * cosAlpha + bendDir * sinAlpha) * l1;
    result.endJointPos = rootPos + dir * dist;
    result.upperRotation = ComputeLookAtBoneRotation(rootPos, result.midJointPos);
    result.lowerRotation = ComputeLookAtBoneRotation(result.midJointPos, result.endJointPos);
    return result;
}

}  // namespace frameflow::animation
