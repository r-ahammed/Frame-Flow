#pragma once

#include "Core/Math.hpp"

namespace frameflow::scene {

enum class ProjectionType {
    Perspective,
    Orthographic
};

/**
 * @brief 3D camera supporting perspective/orthographic projection, orientation, and dirty-cached matrices.
 */
class Camera {
public:
    Camera() = default;

    void SetPosition(const math::Vec3& position);
    const math::Vec3& GetPosition() const { return position_; }

    void SetYawPitch(float yawDegrees, float pitchDegrees);
    float GetYawDegrees() const { return yawDegrees_; }
    float GetPitchDegrees() const { return pitchDegrees_; }

    void LookAt(const math::Vec3& target);

    void SetProjectionType(ProjectionType type);
    ProjectionType GetProjectionType() const { return projectionType_; }

    void SetPerspective(float fovDegrees, float aspectRatio, float nearClip, float farClip);
    void SetOrthographic(float orthoSize, float aspectRatio, float nearClip, float farClip);
    void SetAspectRatio(float aspectRatio);

    float GetFovDegrees() const { return fovDegrees_; }
    float GetAspectRatio() const { return aspectRatio_; }
    float GetNearClip() const { return nearClip_; }
    float GetFarClip() const { return farClip_; }
    float GetOrthoSize() const { return orthoSize_; }

    const math::Vec3& GetForward() const;
    const math::Vec3& GetRight() const;
    const math::Vec3& GetUp() const;

    const math::Mat4& GetViewMatrix() const;
    const math::Mat4& GetProjectionMatrix() const;
    const math::Mat4& GetViewProjectionMatrix() const;

private:
    void UpdateBasisAndView() const;
    void UpdateProjection() const;

    math::Vec3 position_{0.0f, 0.0f, 5.0f};
    float yawDegrees_ = -90.0f;   // Facing -Z by default
    float pitchDegrees_ = 0.0f;

    ProjectionType projectionType_ = ProjectionType::Perspective;
    float fovDegrees_ = 45.0f;
    float orthoSize_ = 10.0f;
    float aspectRatio_ = 16.0f / 9.0f;
    float nearClip_ = 0.1f;
    float farClip_ = 100.0f;

    mutable math::Vec3 forward_{0.0f, 0.0f, -1.0f};
    mutable math::Vec3 right_{1.0f, 0.0f, 0.0f};
    mutable math::Vec3 up_{0.0f, 1.0f, 0.0f};

    mutable math::Mat4 viewMatrix_{1.0f};
    mutable math::Mat4 projectionMatrix_{1.0f};
    mutable math::Mat4 viewProjectionMatrix_{1.0f};

    mutable bool viewDirty_ = true;
    mutable bool projectionDirty_ = true;
    mutable bool vpDirty_ = true;
};

}  // namespace frameflow::scene
