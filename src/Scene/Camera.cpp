#include "Scene/Camera.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::scene {

void Camera::SetPosition(const math::Vec3& position) {
    position_ = position;
    viewDirty_ = true;
    vpDirty_ = true;
}

void Camera::SetYawPitch(float yawDegrees, float pitchDegrees) {
    yawDegrees_ = yawDegrees;
    pitchDegrees_ = std::clamp(pitchDegrees, -89.0f, 89.0f);
    viewDirty_ = true;
    vpDirty_ = true;
}

void Camera::LookAt(const math::Vec3& target) {
    const math::Vec3 dir = math::Normalize(target - position_);
    if (math::LengthSquared(dir) <= math::kEpsilon * math::kEpsilon) {
        return;
    }

    const float pitchRad = std::asin(std::clamp(dir.y, -1.0f, 1.0f));
    const float yawRad = std::atan2(dir.z, dir.x);
    SetYawPitch(math::Degrees(yawRad), math::Degrees(pitchRad));
}

void Camera::SetProjectionType(ProjectionType type) {
    if (projectionType_ != type) {
        projectionType_ = type;
        projectionDirty_ = true;
        vpDirty_ = true;
    }
}

void Camera::SetPerspective(float fovDegrees, float aspectRatio, float nearClip, float farClip) {
    projectionType_ = ProjectionType::Perspective;
    fovDegrees_ = std::clamp(fovDegrees, 1.0f, 179.0f);
    aspectRatio_ = (aspectRatio > 0.0f) ? aspectRatio : 1.0f;
    nearClip_ = nearClip;
    farClip_ = farClip;
    projectionDirty_ = true;
    vpDirty_ = true;
}

void Camera::SetOrthographic(float orthoSize, float aspectRatio, float nearClip, float farClip) {
    projectionType_ = ProjectionType::Orthographic;
    orthoSize_ = (orthoSize > 0.0f) ? orthoSize : 1.0f;
    aspectRatio_ = (aspectRatio > 0.0f) ? aspectRatio : 1.0f;
    nearClip_ = nearClip;
    farClip_ = farClip;
    projectionDirty_ = true;
    vpDirty_ = true;
}

void Camera::SetAspectRatio(float aspectRatio) {
    const float safeAspect = (aspectRatio > 0.0f) ? aspectRatio : 1.0f;
    if (!math::NearlyEqual(aspectRatio_, safeAspect)) {
        aspectRatio_ = safeAspect;
        projectionDirty_ = true;
        vpDirty_ = true;
    }
}

const math::Vec3& Camera::GetForward() const {
    if (viewDirty_) {
        UpdateBasisAndView();
    }
    return forward_;
}

const math::Vec3& Camera::GetRight() const {
    if (viewDirty_) {
        UpdateBasisAndView();
    }
    return right_;
}

const math::Vec3& Camera::GetUp() const {
    if (viewDirty_) {
        UpdateBasisAndView();
    }
    return up_;
}

const math::Mat4& Camera::GetViewMatrix() const {
    if (viewDirty_) {
        UpdateBasisAndView();
    }
    return viewMatrix_;
}

const math::Mat4& Camera::GetProjectionMatrix() const {
    if (projectionDirty_) {
        UpdateProjection();
    }
    return projectionMatrix_;
}

const math::Mat4& Camera::GetViewProjectionMatrix() const {
    if (viewDirty_) {
        UpdateBasisAndView();
    }
    if (projectionDirty_) {
        UpdateProjection();
    }
    if (vpDirty_) {
        viewProjectionMatrix_ = projectionMatrix_ * viewMatrix_;
        vpDirty_ = false;
    }
    return viewProjectionMatrix_;
}

void Camera::UpdateBasisAndView() const {
    const float yawRad = math::Radians(yawDegrees_);
    const float pitchRad = math::Radians(pitchDegrees_);

    math::Vec3 fwd;
    fwd.x = std::cos(yawRad) * std::cos(pitchRad);
    fwd.y = std::sin(pitchRad);
    fwd.z = std::sin(yawRad) * std::cos(pitchRad);

    forward_ = math::Normalize(fwd);
    right_ = math::Normalize(math::Cross(forward_, math::Vec3(0.0f, 1.0f, 0.0f)));
    up_ = math::Normalize(math::Cross(right_, forward_));

    viewMatrix_ = math::LookAt(position_, position_ + forward_, up_);
    viewDirty_ = false;
}

void Camera::UpdateProjection() const {
    if (projectionType_ == ProjectionType::Perspective) {
        projectionMatrix_ = math::Perspective(
            math::Radians(fovDegrees_),
            aspectRatio_,
            nearClip_,
            farClip_
        );
    } else {
        const float halfHeight = orthoSize_ * 0.5f;
        const float halfWidth = halfHeight * aspectRatio_;
        projectionMatrix_ = math::Orthographic(
            -halfWidth,
            halfWidth,
            -halfHeight,
            halfHeight,
            nearClip_,
            farClip_
        );
    }
    projectionDirty_ = false;
}

}  // namespace frameflow::scene
