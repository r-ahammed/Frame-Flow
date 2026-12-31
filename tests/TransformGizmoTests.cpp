#include "Scene/TransformGizmo.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace frameflow::scene;
    using namespace frameflow::math;

    const Vec3 origin(0.0f, 0.0f, 0.0f);

    // 1. Ray aimed at +X gizmo handle (0.6, 0, 0) from (0.6, 0, 5)
    const Ray hitX{{0.6f, 0.0f, 5.0f}, {0.0f, 0.0f, -1.0f}};
    assert(TransformGizmo::HitTestAxis(hitX, origin, 1.15f, 0.16f) == GizmoAxis::X);

    // 2. Ray aimed at +Y gizmo handle (0, 0.7, 0) from (0, 0.7, 5)
    const Ray hitY{{0.0f, 0.7f, 5.0f}, {0.0f, 0.0f, -1.0f}};
    assert(TransformGizmo::HitTestAxis(hitY, origin, 1.15f, 0.16f) == GizmoAxis::Y);

    // 3. Ray-plane drag delta along X
    const Ray dragStart{{0.5f, 0.0f, 5.0f}, {0.0f, 0.0f, -1.0f}};
    const Ray dragEnd{{2.2f, 0.4f, 5.0f}, {0.0f, 0.0f, -1.0f}};
    const Vec3 delta = TransformGizmo::ComputeAxisDragDelta(dragStart, dragEnd, origin, GizmoAxis::X);
    assert(std::fabs(delta.x - 1.7f) < 1e-3f);
    assert(std::fabs(delta.y) < 1e-5f);
    assert(std::fabs(delta.z) < 1e-5f);

    std::cout << "[PASS] TransformGizmoTests passed." << std::endl;
    return 0;
}
