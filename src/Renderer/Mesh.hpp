#pragma once

#include "Core/Math.hpp"

#include <cstdint>
#include <vector>

namespace frameflow::renderer {

struct Vertex {
    math::Vec3 position{0.0f};
    math::Vec3 normal{0.0f, 1.0f, 0.0f};
    math::Vec2 texCoord{0.0f};
    math::Vec3 color{1.0f};
    math::Vec3 tangent{1.0f, 0.0f, 0.0f};
};

/**
 * @brief RAII GPU mesh owning OpenGL VAO, VBO, and EBO handles.
 */
class Mesh {
public:
    Mesh() = default;
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    bool Create(std::vector<Vertex> vertices, const std::vector<uint32_t>& indices);
    void Shutdown();

    void Draw() const;
    void DrawInstanced(uint32_t instanceCount) const;

    bool IsValid() const { return vao_ != 0 && indexCount_ > 0; }
    uint32_t GetIndexCount() const { return indexCount_; }
    unsigned int GetVaoId() const { return vao_; }

    static Mesh CreateQuad(float width = 1.0f, float height = 1.0f);
    static Mesh CreatePlane(float width = 10.0f, float depth = 10.0f, int subdivisions = 1);
    static Mesh CreateCube(float size = 1.0f);
    static Mesh CreateSphere(float radius = 0.5f, int sectors = 24, int stacks = 16);

private:
    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    unsigned int ebo_ = 0;
    uint32_t indexCount_ = 0;
};

}  // namespace frameflow::renderer
