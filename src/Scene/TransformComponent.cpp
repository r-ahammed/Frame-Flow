#include "Scene/TransformComponent.hpp"

namespace frameflow::scene {

void TransformComponent::SetPosition(const math::Vec3& position) {
    position_ = position;
    localDirty_ = true;
    worldDirty_ = true;
}

void TransformComponent::SetRotationDegrees(const math::Vec3& eulerDegrees) {
    rotationDegrees_ = eulerDegrees;
    localDirty_ = true;
    worldDirty_ = true;
}

void TransformComponent::SetScale(const math::Vec3& scale) {
    scale_ = scale;
    localDirty_ = true;
    worldDirty_ = true;
}

const math::Mat4& TransformComponent::GetLocalMatrix() const {
    if (localDirty_) {
        const math::Mat4 t = math::Translate(math::IdentityMat4(), position_);
        const math::Quat q = math::QuatFromEulerRadians(math::Vec3(
            math::Radians(rotationDegrees_.x),
            math::Radians(rotationDegrees_.y),
            math::Radians(rotationDegrees_.z)
        ));
        const math::Mat4 r = math::ToMat4(q);
        const math::Mat4 s = math::Scale(math::IdentityMat4(), scale_);
        localMatrix_ = t * r * s;
        localDirty_ = false;
    }
    return localMatrix_;
}

void TransformComponent::UpdateWorldMatrix(const math::Mat4* parentWorldMatrix) {
    const math::Mat4& local = GetLocalMatrix();
    worldMatrix_ = (parentWorldMatrix != nullptr) ? (*parentWorldMatrix * local) : local;
    worldDirty_ = false;
}

}  // namespace frameflow::scene
