#include "Renderer/InstancedBatch.hpp"

#include <cassert>
#include <iostream>

int main() {
    using namespace frameflow::renderer;
    using namespace frameflow::math;

    const Mat4 proj = Perspective(Radians(60.0f), 16.0f / 9.0f, 0.1f, 50.0f);
    const Mat4 view = LookAt(Vec3(0.0f, 2.0f, 8.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    Frustum frustum;
    frustum.ExtractFromViewProjection(proj * view);

    std::vector<InstanceData> all(100);
    for (int i = 0; i < 100; ++i) {
        if (i < 60) {
            all[i].modelMatrix = Translate(IdentityMat4(), Vec3(static_cast<float>(i % 6) - 2.5f, 0.0f, 0.0f));
        } else {
            // Place 40 instances behind camera / far off-screen
            all[i].modelMatrix = Translate(IdentityMat4(), Vec3(0.0f, 0.0f, 200.0f));
        }
        all[i].boundingRadius = 0.75f;
    }

    std::vector<InstanceData> visible;
    const auto stats = InstancedBatch::FilterVisibleInstances(frustum, all, visible);
    assert(stats.totalInstances == 100);
    assert(stats.visibleInstances == 60);
    assert(stats.culledInstances == 40);
    assert(stats.drawCallsSaved == 59);

    std::cout << "[PASS] InstancedBatchTests passed." << std::endl;
    return 0;
}
