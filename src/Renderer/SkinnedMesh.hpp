#pragma once

#include "Core/Math.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace frameflow::renderer {

inline constexpr int kMaxBonesPerVertex = 4;
inline constexpr int kMaxSkeletonBones = 64;

struct SkinnedVertex {
    math::Vec3 position{0.0f};
    math::Vec3 normal{0.0f, 1.0f, 0.0f};
    math::Vec2 texCoord{0.0f};
    math::Vec3 color{1.0f};
    std::array<int32_t, kMaxBonesPerVertex> boneIds{0, 0, 0, 0};
    std::array<float, kMaxBonesPerVertex> boneWeights{1.0f, 0.0f, 0.0f, 0.0f};
};

/**
 * @brief RAII GPU skinned mesh owning VAO/VBO/EBO with bone IDs and weights.
 */
class SkinnedMesh {
public:
    SkinnedMesh() = default;
    ~SkinnedMesh();

    SkinnedMesh(const SkinnedMesh&) = delete;
    SkinnedMesh& operator=(const SkinnedMesh&) = delete;
    SkinnedMesh(SkinnedMesh&& other) noexcept;
    SkinnedMesh& operator=(SkinnedMesh&& other) noexcept;

    bool Create(const std::vector<SkinnedVertex>& vertices, const std::vector<uint32_t>& indices);
    void Shutdown();
    void Draw() const;

    bool IsValid() const { return vao_ != 0 && indexCount_ > 0; }
    uint32_t GetIndexCount() const { return indexCount_; }

private:
    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int ebo_ = 0;
    uint32_t indexCount_ = 0;
};

}  // namespace frameflow::renderer
