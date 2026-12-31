#include "Scene/TransformGizmo.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace frameflow::scene {

namespace {
float RaySegmentDistance(
    const math::Vec3& rayOrigin,
    const math::Vec3& rayDir,
    const math::Vec3& segStart,
    const math::Vec3& segEnd
) {
    const math::Vec3 u = rayDir;
    const math::Vec3 v = segEnd - segStart;
    const math::Vec3 w = rayOrigin - segStart;

    const float a = math::Dot(u, u);
    const float b = math::Dot(u, v);
    const float c = math::Dot(v, v);
    const float d = math::Dot(u, w);
    const float e = math::Dot(v, w);
    const float denom = a * c - b * b;

    float sc = 0.0f;
    float tc = 0.0f;
    if (denom < 1e-6f) {
        tc = std::clamp((b > 1e-6f ? d / b : 0.0f), 0.0f, 1.0f);
    } else {
        sc = std::max(0.0f, (b * e - c * d) / denom);
        tc = (a * e - b * d) / denom;
        if (tc < 0.0f) {
            tc = 0.0f;
            sc = std::max(0.0f, -d / std::max(a, 1e-6f));
        } else if (tc > 1.0f) {
            tc = 1.0f;
            sc = std::max(0.0f, (-d + b) / std::max(a, 1e-6f));
        }
    }

    const math::Vec3 closestRay = rayOrigin + u * sc;
    const math::Vec3 closestSeg = segStart + v * tc;
    return math::Distance(closestRay, closestSeg);
}

bool IntersectRayPlane(
    const Ray& ray,
    const math::Vec3& planePoint,
    const math::Vec3& planeNormal,
    math::Vec3& outHit
) {
    const float denom = math::Dot(ray.direction, planeNormal);
    if (std::fabs(denom) < 1e-5f) {
        return false;
    }
    const float t = math::Dot(planePoint - ray.origin, planeNormal) / denom;
    if (t < 0.0f) {
        return false;
    }
    outHit = ray.origin + ray.direction * t;
    return true;
}
}  // namespace

math::Vec3 TransformGizmo::AxisDirection(GizmoAxis axis) noexcept {
    switch (axis) {
        case GizmoAxis::X: return {1.0f, 0.0f, 0.0f};
        case GizmoAxis::Y: return {0.0f, 1.0f, 0.0f};
        case GizmoAxis::Z: return {0.0f, 0.0f, 1.0f};
        case GizmoAxis::None: break;
    }
    return {0.0f, 0.0f, 0.0f};
}

GizmoAxis TransformGizmo::HitTestAxis(
    const Ray& ray,
    const math::Vec3& gizmoOrigin,
    float axisLength,
    float hitRadius
) {
    const GizmoAxis axes[3] = {GizmoAxis::X, GizmoAxis::Y, GizmoAxis::Z};
    GizmoAxis bestAxis = GizmoAxis::None;
    float bestDist = hitRadius;

    for (GizmoAxis axis : axes) {
        const math::Vec3 dir = AxisDirection(axis);
        const float dist = RaySegmentDistance(
            ray.origin,
            math::Normalize(ray.direction),
            gizmoOrigin,
            gizmoOrigin + dir * axisLength
        );
        if (dist < bestDist) {
            bestDist = dist;
            bestAxis = axis;
        }
    }
    return bestAxis;
}

math::Vec3 TransformGizmo::ComputeAxisDragDelta(
    const Ray& startRay,
    const Ray& currentRay,
    const math::Vec3& gizmoOrigin,
    GizmoAxis axis
) {
    if (axis == GizmoAxis::None) {
        return {0.0f, 0.0f, 0.0f};
    }

    const math::Vec3 axisDir = AxisDirection(axis);
    const math::Vec3 viewDir = math::Normalize(startRay.direction);
    math::Vec3 planeTangent = math::Cross(axisDir, viewDir);
    if (math::LengthSquared(planeTangent) < 1e-5f) {
        planeTangent = math::Cross(axisDir, math::Vec3{0.0f, 1.0f, 0.0f});
    }
    const math::Vec3 planeNormal = math::Normalize(math::Cross(planeTangent, axisDir));

    math::Vec3 startHit{0.0f};
    math::Vec3 currHit{0.0f};
    if (!IntersectRayPlane(startRay, gizmoOrigin, planeNormal, startHit) ||
        !IntersectRayPlane(currentRay, gizmoOrigin, planeNormal, currHit)) {
        return {0.0f, 0.0f, 0.0f};
    }

    const float projected = math::Dot(currHit - startHit, axisDir);
    return axisDir * projected;
}

}  // namespace frameflow::scene
