#pragma once

#include "Core/Math.hpp"
#include "Renderer/Frustum.hpp"
#include "Renderer/Mesh.hpp"
#include "Renderer/Shader.hpp"

#include <cstdint>
#include <vector>

namespace frameflow::renderer {

struct InstanceData {
    math::Mat4 modelMatrix{1.0f};
    math::Vec4 colorTint{1.0f};
    float boundingRadius = 1.0f;
};

struct InstancedBatchStats {
    std::size_t totalInstances = 0;
    std::size_t visibleInstances = 0;
    std::size_t culledInstances = 0;
    std::size_t drawCallsSaved = 0;
};

/**
 * @brief Frustum-culled GPU instanced batcher using glDrawElementsInstanced
 *        to minimize draw calls and CPU/GPU overhead on 4 GB VRAM hardware.
 */
class InstancedBatch {
public:
    explicit InstancedBatch(std::size_t maxInstances = 4096);
    ~InstancedBatch();

    InstancedBatch(const InstancedBatch&) = delete;
    InstancedBatch& operator=(const InstancedBatch&) = delete;
    InstancedBatch(InstancedBatch&&) = delete;
    InstancedBatch& operator=(InstancedBatch&&) = delete;

    static InstancedBatchStats FilterVisibleInstances(
        const Frustum& frustum,
        const std::vector<InstanceData>& allInstances,
        std::vector<InstanceData>& outVisible
    );

    bool CreateGpuResources(const Mesh& targetMesh);
    void DestroyGpuResources();

    void Draw(
        const Mesh& targetMesh,
        const std::vector<InstanceData>& visibleInstances,
        const math::Mat4& viewProjection
    );

    std::size_t GetCapacity() const noexcept { return maxInstances_; }
    bool IsGpuReady() const noexcept { return gpuReady_; }

private:
    struct GpuInstancePayload {
        math::Mat4 model;
        math::Vec4 color;
    };

    std::size_t maxInstances_;
    std::vector<GpuInstancePayload> uploadScratch_;
    unsigned int instanceVbo_ = 0;
    Shader instancedShader_;
    bool gpuReady_ = false;
};

}  // namespace frameflow::renderer
