#pragma once

#include "Renderer/Shader.hpp"

namespace frameflow::renderer {

/**
 * @brief RAII OpenGL renderer responsible for viewport setup, depth-tested frame clearing, and primitive drawing.
 */
class Renderer {
public:
    Renderer() = default;
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    bool Initialize(int viewportWidth, int viewportHeight);
    void Shutdown();

    void SetViewport(int width, int height);
    void BeginFrame(float r, float g, float b, float a) const;
    void DrawTriangle() const;
    void DrawCube(float angleRadians) const;

    bool IsInitialized() const { return initialized_; }

private:
    Shader triangleShader_;
    unsigned int triangleVao_ = 0;
    unsigned int triangleVbo_ = 0;

    Shader cubeShader_;
    unsigned int cubeVao_ = 0;
    unsigned int cubeVbo_ = 0;
    unsigned int cubeEbo_ = 0;

    int viewportWidth_ = 1;
    int viewportHeight_ = 1;
    bool initialized_ = false;
};

}  // namespace frameflow::renderer
