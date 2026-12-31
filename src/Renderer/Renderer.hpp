#pragma once

#include "Core/Math.hpp"
#include "Renderer/Framebuffer.hpp"
#include "Renderer/Light.hpp"
#include "Renderer/Material.hpp"
#include "Renderer/Mesh.hpp"
#include "Renderer/Shader.hpp"
#include "Renderer/SkinnedMesh.hpp"
#include "Renderer/Texture2D.hpp"

#include <vector>

namespace frameflow::renderer {

enum class VisualStyle {
    RealisticLit = 0,
    AnimeCel,
    Cartoon3D,
    MinecraftVoxel
};

struct RenderEnvironmentSettings {
    VisualStyle style = VisualStyle::RealisticLit;
    math::Vec3 fogColor{0.08f, 0.09f, 0.12f};
    float fogDensity = 0.035f;
    float fogHeightFalloff = 0.22f;
    bool fogEnabled = true;
    bool godRaysEnabled = true;
    float godRayIntensity = 0.22f;
    float exposure = 1.1f;
    float vignetteStrength = 0.18f;
    bool bloomEnabled = true;
    float bloomThreshold = 1.0f;
    float bloomIntensity = 0.35f;
    float chromaticAberration = 0.0015f;
    float filmGrain = 0.02f;
    float saturation = 1.05f;
    float contrast = 1.02f;
};

/**
 * @brief RAII Multi-Pass OpenGL renderer (Shadow Pass -> HDR Lit+Fog Geometry Pass -> ACES Post-Process Pass).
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
    float GetViewportAspect() const;

    void BeginFrame(float r, float g, float b, float a) const;

    // Pass 1: Directional Shadow Map Pass
    math::Mat4 ComputeLightSpaceMatrix(const DirectionalLight& dirLight) const;
    void BeginShadowPass();
    void DrawShadowCaster(const Mesh& mesh, const math::Mat4& model, const math::Mat4& lightSpaceMatrix) const;
    void EndShadowPass() const;

    // Pass 2: HDR Geometry + Lighting + PCF Shadows + Fog Pass
    void DrawMesh(
        const Mesh& mesh,
        const Material& material,
        const math::Mat4& model,
        const math::Mat4& view,
        const math::Mat4& projection,
        const math::Vec3& cameraPos,
        const DirectionalLight& dirLight,
        const PointLight& pointLight,
        const math::Mat4* lightSpaceMatrix = nullptr,
        const RenderEnvironmentSettings* envSettings = nullptr
    ) const;

    void DrawSkinnedMesh(
        const SkinnedMesh& mesh,
        const Material& material,
        const std::vector<math::Mat4>& bonePalette,
        const math::Mat4& model,
        const math::Mat4& view,
        const math::Mat4& projection,
        const math::Vec3& cameraPos,
        const DirectionalLight& dirLight,
        const PointLight& pointLight,
        const math::Mat4* lightSpaceMatrix = nullptr,
        const RenderEnvironmentSettings* envSettings = nullptr
    ) const;

    // Pass 3: Post-Processing (ACES Tone Mapping + Gamma + Vignette)
    void ApplyPostProcess(
        unsigned int hdrColorTextureId,
        const Framebuffer& targetFbo,
        const RenderEnvironmentSettings& settings
    ) const;

    void DrawGizmoAxes(
        const math::Vec3& worldPosition,
        const math::Mat4& view,
        const math::Mat4& projection,
        float axisLength = 1.15f
    ) const;

    void DrawOutline(
        const Mesh& mesh,
        const math::Mat4& model,
        const math::Mat4& view,
        const math::Mat4& projection,
        float thickness = 0.025f
    ) const;

    const Shader& GetLitShader() const { return litShader_; }
    const Texture2D& GetWhiteTexture() const { return whiteTexture_; }
    const Texture2D& GetCheckerTexture() const { return checkerTexture_; }
    const Mesh& GetCubeMesh() const { return cubeMesh_; }
    const Mesh& GetSphereMesh() const { return sphereMesh_; }
    const Mesh& GetPlaneMesh() const { return planeMesh_; }
    const Mesh& GetQuadMesh() const { return quadMesh_; }

    bool IsInitialized() const { return initialized_; }

private:
    Shader litShader_;
    Shader skinnedLitShader_;
    Shader shadowShader_;
    Shader postProcessShader_;
    Shader bloomBlurShader_;
    Shader outlineShader_;
    Shader gizmoShader_;

    Framebuffer shadowFbo_;
    Framebuffer bloomPingFbo_;
    Framebuffer bloomPongFbo_;
    Texture2D whiteTexture_;
    Texture2D checkerTexture_;
    Texture2D defaultNormalTexture_;

    Mesh cubeMesh_;
    Mesh sphereMesh_;
    Mesh planeMesh_;
    Mesh quadMesh_;

    unsigned int gizmoVao_ = 0;
    unsigned int gizmoVbo_ = 0;
    unsigned int fullscreenVao_ = 0;

    int viewportWidth_ = 1;
    int viewportHeight_ = 1;
    bool initialized_ = false;
};

}  // namespace frameflow::renderer
