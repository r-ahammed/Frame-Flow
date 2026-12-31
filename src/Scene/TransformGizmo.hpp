#pragma once

#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

namespace frameflow::scene {

enum class GizmoAxis {
    None = 0,
    X,
    Y,
    Z
};

/**
 * @brief Ray-segment hit testing and ray-plane axis projection for interactive
 *        3D viewport Transform Gizmos (Translate, Rotate, Scale).
 */
class TransformGizmo {
public:
    static math::Vec3 AxisDirection(GizmoAxis axis) noexcept;

    static GizmoAxis HitTestAxis(
        const Ray& ray,
        const math::Vec3& gizmoOrigin,
        float axisLength = 1.15f,
        float hitRadius = 0.16f
    );

    static math::Vec3 ComputeAxisDragDelta(
        const Ray& startRay,
        const Ray& currentRay,
        const math::Vec3& gizmoOrigin,
        GizmoAxis axis
    );
};

}  // namespace frameflow::scene
