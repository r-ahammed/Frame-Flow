#pragma once

#include "Core/Math.hpp"
#include "Renderer/Shader.hpp"
#include "Renderer/Texture2D.hpp"

namespace frameflow::renderer {

/**
 * @brief Binds a shared Shader, optional diffuse & normal Texture2D maps, and Blinn-Phong surface parameters.
 */
struct Material {
    const Shader* shader = nullptr;
    const Texture2D* diffuseTexture = nullptr;
    const Texture2D* normalTexture = nullptr;

    math::Vec3 baseColor{1.0f, 1.0f, 1.0f};
    math::Vec3 shadowTint{0.72f, 0.74f, 0.92f};
    float specularStrength = 0.5f;
    float shininess = 32.0f;
    float metallic = 0.0f;
    float roughness = 0.45f;
    float rimStrength = 0.35f;
    float celSpecThreshold = 0.45f;
    bool useVertexColor = true;

    void Bind(const Texture2D& fallbackWhiteTexture, const Texture2D* fallbackNormalTexture = nullptr) const;
};

}  // namespace frameflow::renderer
