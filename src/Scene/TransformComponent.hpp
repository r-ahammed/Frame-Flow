#pragma once

#include "Core/Math.hpp"

namespace frameflow::scene {

/**
 * @brief Local TRS transform with dirty-cached local and world matrices.
 */
class TransformComponent {
public:
    void SetPosition(const math::Vec3& position);
    const math::Vec3& GetPosition() const { return position_; }

    void SetRotationDegrees(const math::Vec3& eulerDegrees);
    const math::Vec3& GetRotationDegrees() const { return rotationDegrees_; }

    void SetScale(const math::Vec3& scale);
    const math::Vec3& GetScale() const { return scale_; }

    const math::Mat4& GetLocalMatrix() const;
    const math::Mat4& GetWorldMatrix() const { return worldMatrix_; }

    void UpdateWorldMatrix(const math::Mat4* parentWorldMatrix);
    void MarkWorldDirty() { worldDirty_ = true; }
    bool IsWorldDirty() const { return worldDirty_ || localDirty_; }

private:
    math::Vec3 position_{0.0f, 0.0f, 0.0f};
    math::Vec3 rotationDegrees_{0.0f, 0.0f, 0.0f};
    math::Vec3 scale_{1.0f, 1.0f, 1.0f};

    mutable math::Mat4 localMatrix_{1.0f};
    math::Mat4 worldMatrix_{1.0f};
    mutable bool localDirty_ = true;
    bool worldDirty_ = true;
};

}  // namespace frameflow::scene
