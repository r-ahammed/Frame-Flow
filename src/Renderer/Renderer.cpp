#include "Renderer/Renderer.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <string>

namespace frameflow::renderer {

namespace {

constexpr const char* kTriangleVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 vColor;

void main() {
    gl_Position = vec4(aPos, 1.0);
    vColor = aColor;
}
)glsl";

constexpr const char* kTriangleFragmentShader = R"glsl(
#version 450 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)glsl";

constexpr const char* kCubeVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 uMVP;

out vec3 vColor;

void main() {
    gl_Position = uMVP * vec4(aPos, 1.0);
    vColor = aColor;
}
)glsl";

constexpr const char* kCubeFragmentShader = R"glsl(
#version 450 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)glsl";

using Mat4 = std::array<float, 16>;

Mat4 MakeIdentity() {
    return {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
}

Mat4 Multiply(const Mat4& a, const Mat4& b) {
    Mat4 out{};
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a[static_cast<size_t>(k * 4 + row)] * b[static_cast<size_t>(col * 4 + k)];
            }
            out[static_cast<size_t>(col * 4 + row)] = sum;
        }
    }
    return out;
}

Mat4 MakeTranslation(float x, float y, float z) {
    Mat4 m = MakeIdentity();
    m[12] = x;
    m[13] = y;
    m[14] = z;
    return m;
}

Mat4 MakeRotationX(float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    Mat4 m = MakeIdentity();
    m[5] = c;
    m[6] = s;
    m[9] = -s;
    m[10] = c;
    return m;
}

Mat4 MakeRotationY(float radians) {
    const float c = std::cos(radians);
    const float s = std::sin(radians);
    Mat4 m = MakeIdentity();
    m[0] = c;
    m[2] = -s;
    m[8] = s;
    m[10] = c;
    return m;
}

Mat4 MakePerspective(float fovYRadians, float aspect, float nearZ, float farZ) {
    const float f = 1.0f / std::tan(fovYRadians * 0.5f);
    Mat4 m{};
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (farZ + nearZ) / (nearZ - farZ);
    m[11] = -1.0f;
    m[14] = (2.0f * farZ * nearZ) / (nearZ - farZ);
    return m;
}

void CheckGlErrors([[maybe_unused]] std::string_view context) {
#ifndef NDEBUG
    while (true) {
        const GLenum err = glGetError();
        if (err == GL_NO_ERROR) {
            break;
        }
        core::LogError(
            "Renderer",
            "OpenGL error 0x" + std::to_string(static_cast<unsigned int>(err)) + " at " + std::string(context)
        );
    }
#endif
}

}  // namespace

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize(int viewportWidth, int viewportHeight) {
    if (initialized_) {
        return true;
    }

    const GLubyte* rendererStr = glGetString(GL_RENDERER);
    const GLubyte* versionStr = glGetString(GL_VERSION);
    core::LogInfo(
        "Renderer",
        std::string("OpenGL Device: ") + (rendererStr ? reinterpret_cast<const char*>(rendererStr) : "Unknown")
    );
    core::LogInfo(
        "Renderer",
        std::string("OpenGL Version: ") + (versionStr ? reinterpret_cast<const char*>(versionStr) : "Unknown")
    );

    SetViewport(viewportWidth, viewportHeight);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    if (!triangleShader_.CompileFromSource(kTriangleVertexShader, kTriangleFragmentShader)) {
        core::LogError("Renderer", "Failed to initialize triangle shader.");
        Shutdown();
        return false;
    }

    if (!cubeShader_.CompileFromSource(kCubeVertexShader, kCubeFragmentShader)) {
        core::LogError("Renderer", "Failed to initialize cube shader.");
        Shutdown();
        return false;
    }

    // Triangle VAO/VBO (Project 6)
    constexpr std::array<float, 18> kTriangleVertices = {
        -0.55f, -0.45f, 0.0f,  0.95f, 0.25f, 0.25f,
         0.55f, -0.45f, 0.0f,  0.25f, 0.90f, 0.40f,
         0.00f,  0.60f, 0.0f,  0.25f, 0.55f, 0.98f
    };

    glGenVertexArrays(1, &triangleVao_);
    glGenBuffers(1, &triangleVbo_);
    glBindVertexArray(triangleVao_);
    glBindBuffer(GL_ARRAY_BUFFER, triangleVbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(kTriangleVertices)), kTriangleVertices.data(), GL_STATIC_DRAW);

    constexpr GLsizei stride = 6 * static_cast<GLsizei>(sizeof(float));
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Indexed 3D Cube VAO/VBO/EBO with 6 distinct face colors (Project 7)
    constexpr std::array<float, 24 * 6> kCubeVertices = {
        // Front (+Z) - Coral Red
        -0.5f, -0.5f,  0.5f,  0.92f, 0.30f, 0.28f,
         0.5f, -0.5f,  0.5f,  0.92f, 0.30f, 0.28f,
         0.5f,  0.5f,  0.5f,  0.92f, 0.30f, 0.28f,
        -0.5f,  0.5f,  0.5f,  0.92f, 0.30f, 0.28f,
        // Back (-Z) - Emerald Green
         0.5f, -0.5f, -0.5f,  0.25f, 0.80f, 0.48f,
        -0.5f, -0.5f, -0.5f,  0.25f, 0.80f, 0.48f,
        -0.5f,  0.5f, -0.5f,  0.25f, 0.80f, 0.48f,
         0.5f,  0.5f, -0.5f,  0.25f, 0.80f, 0.48f,
        // Left (-X) - Sky Blue
        -0.5f, -0.5f, -0.5f,  0.28f, 0.58f, 0.96f,
        -0.5f, -0.5f,  0.5f,  0.28f, 0.58f, 0.96f,
        -0.5f,  0.5f,  0.5f,  0.28f, 0.58f, 0.96f,
        -0.5f,  0.5f, -0.5f,  0.28f, 0.58f, 0.96f,
        // Right (+X) - Amber Gold
         0.5f, -0.5f,  0.5f,  0.95f, 0.72f, 0.22f,
         0.5f, -0.5f, -0.5f,  0.95f, 0.72f, 0.22f,
         0.5f,  0.5f, -0.5f,  0.95f, 0.72f, 0.22f,
         0.5f,  0.5f,  0.5f,  0.95f, 0.72f, 0.22f,
        // Top (+Y) - Lavender Violet
        -0.5f,  0.5f,  0.5f,  0.68f, 0.44f, 0.95f,
         0.5f,  0.5f,  0.5f,  0.68f, 0.44f, 0.95f,
         0.5f,  0.5f, -0.5f,  0.68f, 0.44f, 0.95f,
        -0.5f,  0.5f, -0.5f,  0.68f, 0.44f, 0.95f,
        // Bottom (-Y) - Cyan Teal
        -0.5f, -0.5f, -0.5f,  0.20f, 0.80f, 0.82f,
         0.5f, -0.5f, -0.5f,  0.20f, 0.80f, 0.82f,
         0.5f, -0.5f,  0.5f,  0.20f, 0.80f, 0.82f,
        -0.5f, -0.5f,  0.5f,  0.20f, 0.80f, 0.82f
    };

    constexpr std::array<uint32_t, 36> kCubeIndices = {
         0,  1,  2,   2,  3,  0,  // Front
         4,  5,  6,   6,  7,  4,  // Back
         8,  9, 10,  10, 11,  8,  // Left
        12, 13, 14,  14, 15, 12,  // Right
        16, 17, 18,  18, 19, 16,  // Top
        20, 21, 22,  22, 23, 20   // Bottom
    };

    glGenVertexArrays(1, &cubeVao_);
    glGenBuffers(1, &cubeVbo_);
    glGenBuffers(1, &cubeEbo_);

    glBindVertexArray(cubeVao_);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(kCubeVertices)), kCubeVertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEbo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(kCubeIndices)), kCubeIndices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<const void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    CheckGlErrors("Renderer::Initialize");
    initialized_ = true;
    return true;
}

void Renderer::Shutdown() {
    if (cubeEbo_ != 0) {
        glDeleteBuffers(1, &cubeEbo_);
        cubeEbo_ = 0;
    }
    if (cubeVbo_ != 0) {
        glDeleteBuffers(1, &cubeVbo_);
        cubeVbo_ = 0;
    }
    if (cubeVao_ != 0) {
        glDeleteVertexArrays(1, &cubeVao_);
        cubeVao_ = 0;
    }
    cubeShader_.Shutdown();

    if (triangleVbo_ != 0) {
        glDeleteBuffers(1, &triangleVbo_);
        triangleVbo_ = 0;
    }
    if (triangleVao_ != 0) {
        glDeleteVertexArrays(1, &triangleVao_);
        triangleVao_ = 0;
    }
    triangleShader_.Shutdown();

    initialized_ = false;
}

void Renderer::SetViewport(int width, int height) {
    if (width > 0 && height > 0) {
        viewportWidth_ = width;
        viewportHeight_ = height;
        glViewport(0, 0, width, height);
    }
}

void Renderer::BeginFrame(float r, float g, float b, float a) const {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::DrawTriangle() const {
    if (!initialized_) {
        return;
    }

    triangleShader_.Bind();
    glBindVertexArray(triangleVao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);
    triangleShader_.Unbind();
}

void Renderer::DrawCube(float angleRadians) const {
    if (!initialized_) {
        return;
    }

    const float aspect = static_cast<float>(viewportWidth_) / static_cast<float>(viewportHeight_);
    const Mat4 projection = MakePerspective(0.78539816f, aspect, 0.1f, 100.0f);
    const Mat4 view = MakeTranslation(0.0f, 0.0f, -3.0f);
    const Mat4 model = Multiply(MakeRotationY(angleRadians), MakeRotationX(angleRadians * 0.65f));
    const Mat4 mvp = Multiply(projection, Multiply(view, model));

    cubeShader_.Bind();
    cubeShader_.SetMat4("uMVP", mvp.data());
    glBindVertexArray(cubeVao_);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
    cubeShader_.Unbind();
    CheckGlErrors("Renderer::DrawCube");
}

}  // namespace frameflow::renderer
