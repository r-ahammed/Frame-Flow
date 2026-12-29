#include "Renderer/Mesh.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace frameflow::renderer {

namespace {

void ComputeTangents(std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices) {
    for (auto& v : vertices) {
        v.tangent = math::Vec3(0.0f);
    }

    for (size_t i = 0; i + 2 < indices.size(); i += 3) {
        Vertex& v0 = vertices[indices[i + 0]];
        Vertex& v1 = vertices[indices[i + 1]];
        Vertex& v2 = vertices[indices[i + 2]];

        const math::Vec3 edge1 = v1.position - v0.position;
        const math::Vec3 edge2 = v2.position - v0.position;
        const math::Vec2 dUV1 = v1.texCoord - v0.texCoord;
        const math::Vec2 dUV2 = v2.texCoord - v0.texCoord;

        const float det = dUV1.x * dUV2.y - dUV2.x * dUV1.y;
        if (std::fabs(det) <= math::kEpsilon) {
            continue;
        }

        const float invDet = 1.0f / det;
        const math::Vec3 t(
            invDet * (dUV2.y * edge1.x - dUV1.y * edge2.x),
            invDet * (dUV2.y * edge1.y - dUV1.y * edge2.y),
            invDet * (dUV2.y * edge1.z - dUV1.y * edge2.z)
        );
        v0.tangent += t;
        v1.tangent += t;
        v2.tangent += t;
    }

    for (auto& v : vertices) {
        const math::Vec3 n = math::Normalize(v.normal);
        // Gram-Schmidt orthogonalization
        math::Vec3 t = v.tangent - n * math::Dot(n, v.tangent);
        if (math::LengthSquared(t) <= math::kEpsilon * math::kEpsilon) {
            const math::Vec3 up = (std::fabs(n.y) < 0.99f) ? math::Vec3(0.0f, 1.0f, 0.0f) : math::Vec3(1.0f, 0.0f, 0.0f);
            t = math::Cross(up, n);
        }
        v.tangent = math::Normalize(t);
    }
}

}  // namespace

Mesh::~Mesh() {
    Shutdown();
}

Mesh::Mesh(Mesh&& other) noexcept
    : vao_(other.vao_),
      vbo_(other.vbo_),
      ebo_(other.ebo_),
      indexCount_(other.indexCount_) {
    other.vao_ = 0;
    other.vbo_ = 0;
    other.ebo_ = 0;
    other.indexCount_ = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        Shutdown();
        vao_ = other.vao_;
        vbo_ = other.vbo_;
        ebo_ = other.ebo_;
        indexCount_ = other.indexCount_;
        other.vao_ = 0;
        other.vbo_ = 0;
        other.ebo_ = 0;
        other.indexCount_ = 0;
    }
    return *this;
}

bool Mesh::Create(std::vector<Vertex> vertices, const std::vector<uint32_t>& indices) {
    Shutdown();

    if (vertices.empty() || indices.empty()) {
        core::LogError("Renderer", "Mesh::Create called with empty vertices or indices.");
        return false;
    }

    ComputeTangents(vertices, indices);

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(indices.size() * sizeof(uint32_t)),
        indices.data(),
        GL_STATIC_DRAW
    );

    constexpr GLsizei stride = static_cast<GLsizei>(sizeof(Vertex));
    // location 0: position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(0);
    // location 1: normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(1);
    // location 2: texCoord
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offsetof(Vertex, texCoord)));
    glEnableVertexAttribArray(2);
    // location 3: color
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offsetof(Vertex, color)));
    glEnableVertexAttribArray(3);
    // location 4: tangent
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(offsetof(Vertex, tangent)));
    glEnableVertexAttribArray(4);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    indexCount_ = static_cast<uint32_t>(indices.size());
    return true;
}

void Mesh::Shutdown() {
    if (ebo_ != 0) {
        glDeleteBuffers(1, &ebo_);
        ebo_ = 0;
    }
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    indexCount_ = 0;
}

void Mesh::Draw() const {
    if (!IsValid()) {
        return;
    }
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount_), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::DrawInstanced(uint32_t instanceCount) const {
    if (!IsValid() || instanceCount == 0) {
        return;
    }
    glBindVertexArray(vao_);
    glDrawElementsInstanced(
        GL_TRIANGLES,
        static_cast<GLsizei>(indexCount_),
        GL_UNSIGNED_INT,
        nullptr,
        static_cast<GLsizei>(instanceCount)
    );
    glBindVertexArray(0);
}

Mesh Mesh::CreateQuad(float width, float height) {
    const float hw = width * 0.5f;
    const float hh = height * 0.5f;
    const math::Vec3 n(0.0f, 0.0f, 1.0f);
    const math::Vec3 c(1.0f, 1.0f, 1.0f);

    std::vector<Vertex> vertices = {
        {{-hw, -hh, 0.0f}, n, {0.0f, 0.0f}, c},
        {{ hw, -hh, 0.0f}, n, {1.0f, 0.0f}, c},
        {{ hw,  hh, 0.0f}, n, {1.0f, 1.0f}, c},
        {{-hw,  hh, 0.0f}, n, {0.0f, 1.0f}, c},
    };
    std::vector<uint32_t> indices = {0, 1, 2, 2, 3, 0};

    Mesh mesh;
    mesh.Create(vertices, indices);
    return mesh;
}

Mesh Mesh::CreatePlane(float width, float depth, int subdivisions) {
    const int div = std::max(1, subdivisions);
    const float halfW = width * 0.5f;
    const float halfD = depth * 0.5f;
    const math::Vec3 n(0.0f, 1.0f, 0.0f);
    const math::Vec3 c(0.85f, 0.87f, 0.90f);

    std::vector<Vertex> vertices;
    vertices.reserve(static_cast<size_t>((div + 1) * (div + 1)));
    for (int z = 0; z <= div; ++z) {
        const float tz = static_cast<float>(z) / static_cast<float>(div);
        const float pz = -halfD + tz * depth;
        for (int x = 0; x <= div; ++x) {
            const float tx = static_cast<float>(x) / static_cast<float>(div);
            const float px = -halfW + tx * width;
            vertices.push_back({{px, 0.0f, pz}, n, {tx, tz}, c});
        }
    }

    std::vector<uint32_t> indices;
    indices.reserve(static_cast<size_t>(div * div * 6));
    const uint32_t rowStride = static_cast<uint32_t>(div + 1);
    for (int z = 0; z < div; ++z) {
        for (int x = 0; x < div; ++x) {
            const uint32_t i0 = static_cast<uint32_t>(z) * rowStride + static_cast<uint32_t>(x);
            const uint32_t i1 = i0 + 1;
            const uint32_t i2 = i0 + rowStride;
            const uint32_t i3 = i2 + 1;
            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);
            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }

    Mesh mesh;
    mesh.Create(vertices, indices);
    return mesh;
}

Mesh Mesh::CreateCube(float size) {
    const float h = size * 0.5f;

    const std::vector<Vertex> vertices = {
        // Front (+Z) - Coral Red
        {{-h, -h,  h}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}, {0.92f, 0.30f, 0.28f}},
        {{ h, -h,  h}, { 0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}, {0.92f, 0.30f, 0.28f}},
        {{ h,  h,  h}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}, {0.92f, 0.30f, 0.28f}},
        {{-h,  h,  h}, { 0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}, {0.92f, 0.30f, 0.28f}},
        // Back (-Z) - Emerald Green
        {{ h, -h, -h}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}, {0.25f, 0.80f, 0.48f}},
        {{-h, -h, -h}, { 0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}, {0.25f, 0.80f, 0.48f}},
        {{-h,  h, -h}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}, {0.25f, 0.80f, 0.48f}},
        {{ h,  h, -h}, { 0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}, {0.25f, 0.80f, 0.48f}},
        // Left (-X) - Sky Blue
        {{-h, -h, -h}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}, {0.28f, 0.58f, 0.96f}},
        {{-h, -h,  h}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, {0.28f, 0.58f, 0.96f}},
        {{-h,  h,  h}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}, {0.28f, 0.58f, 0.96f}},
        {{-h,  h, -h}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, {0.28f, 0.58f, 0.96f}},
        // Right (+X) - Amber Gold
        {{ h, -h,  h}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}, {0.95f, 0.72f, 0.22f}},
        {{ h, -h, -h}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}, {0.95f, 0.72f, 0.22f}},
        {{ h,  h, -h}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}, {0.95f, 0.72f, 0.22f}},
        {{ h,  h,  h}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}, {0.95f, 0.72f, 0.22f}},
        // Top (+Y) - Lavender Violet
        {{-h,  h,  h}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}, {0.68f, 0.44f, 0.95f}},
        {{ h,  h,  h}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}, {0.68f, 0.44f, 0.95f}},
        {{ h,  h, -h}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}, {0.68f, 0.44f, 0.95f}},
        {{-h,  h, -h}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}, {0.68f, 0.44f, 0.95f}},
        // Bottom (-Y) - Cyan Teal
        {{-h, -h, -h}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}, {0.20f, 0.80f, 0.82f}},
        {{ h, -h, -h}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}, {0.20f, 0.80f, 0.82f}},
        {{ h, -h,  h}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}, {0.20f, 0.80f, 0.82f}},
        {{-h, -h,  h}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}, {0.20f, 0.80f, 0.82f}},
    };

    const std::vector<uint32_t> indices = {
         0,  1,  2,   2,  3,  0,
         4,  5,  6,   6,  7,  4,
         8,  9, 10,  10, 11,  8,
        12, 13, 14,  14, 15, 12,
        16, 17, 18,  18, 19, 16,
        20, 21, 22,  22, 23, 20
    };

    Mesh mesh;
    mesh.Create(vertices, indices);
    return mesh;
}

Mesh Mesh::CreateSphere(float radius, int sectors, int stacks) {
    const int sec = std::max(3, sectors);
    const int stk = std::max(2, stacks);

    std::vector<Vertex> vertices;
    vertices.reserve(static_cast<size_t>((stk + 1) * (sec + 1)));

    for (int i = 0; i <= stk; ++i) {
        const float stackAngle = math::kPi * 0.5f - static_cast<float>(i) * (math::kPi / static_cast<float>(stk));
        const float xy = radius * std::cos(stackAngle);
        const float y = radius * std::sin(stackAngle);
        const float v = static_cast<float>(i) / static_cast<float>(stk);

        for (int j = 0; j <= sec; ++j) {
            const float sectorAngle = static_cast<float>(j) * (2.0f * math::kPi / static_cast<float>(sec));
            const float x = xy * std::cos(sectorAngle);
            const float z = xy * std::sin(sectorAngle);
            const float u = static_cast<float>(j) / static_cast<float>(sec);

            const math::Vec3 pos(x, y, z);
            const math::Vec3 normal = math::Normalize(pos);
            const math::Vec3 color = normal * 0.5f + math::Vec3(0.5f);
            vertices.push_back({pos, normal, {u, v}, color});
        }
    }

    std::vector<uint32_t> indices;
    indices.reserve(static_cast<size_t>(stk * sec * 6));
    for (int i = 0; i < stk; ++i) {
        uint32_t k1 = static_cast<uint32_t>(i * (sec + 1));
        uint32_t k2 = k1 + static_cast<uint32_t>(sec + 1);
        for (int j = 0; j < sec; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stk - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    Mesh mesh;
    mesh.Create(vertices, indices);
    return mesh;
}

}  // namespace frameflow::renderer
