#include "Renderer/Renderer.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>

#include <string>

namespace frameflow::renderer {

namespace {

constexpr int kShadowMapSize = 1024;

constexpr const char* kShadowVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
uniform mat4 uLightSpaceMatrix;
uniform mat4 uModel;
void main() {
    gl_Position = uLightSpaceMatrix * uModel * vec4(aPos, 1.0);
}
)glsl";

constexpr const char* kShadowFragmentShader = R"glsl(
#version 450 core
void main() {}
)glsl";

constexpr const char* kLitVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in vec3 aColor;
layout (location = 4) in vec3 aTangent;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;
uniform mat4 uLightSpaceMatrix;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vTexCoord;
out vec3 vColor;
out vec4 vLightSpacePos;
out mat3 vTBN;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;
    vec3 N = normalize(uNormalMatrix * aNormal);
    vec3 T = normalize(uNormalMatrix * aTangent);
    T = normalize(T - dot(T, N) * N);
    vec3 B = cross(N, T);
    vTBN = mat3(T, B, N);
    vNormal = N;
    vTexCoord = aTexCoord;
    vColor = aColor;
    vLightSpacePos = uLightSpaceMatrix * worldPos;
    gl_Position = uProjection * uView * worldPos;
}
)glsl";

constexpr const char* kSkinnedVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in vec3 aColor;
layout (location = 4) in ivec4 aBoneIds;
layout (location = 5) in vec4 aBoneWeights;

const int MAX_BONES = 64;
uniform mat4 uBoneMatrices[MAX_BONES];
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;
uniform mat4 uLightSpaceMatrix;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vTexCoord;
out vec3 vColor;
out vec4 vLightSpacePos;
out mat3 vTBN;

void main() {
    mat4 skinMatrix = mat4(0.0);
    float totalWeight = 0.0;
    for (int i = 0; i < 4; ++i) {
        int boneId = aBoneIds[i];
        float w = aBoneWeights[i];
        if (boneId >= 0 && boneId < MAX_BONES && w > 0.0) {
            skinMatrix += uBoneMatrices[boneId] * w;
            totalWeight += w;
        }
    }
    if (totalWeight <= 0.0001) {
        skinMatrix = mat4(1.0);
    }

    vec4 localPos = skinMatrix * vec4(aPos, 1.0);
    vec3 localNormal = mat3(skinMatrix) * aNormal;

    vec4 worldPos = uModel * localPos;
    vWorldPos = worldPos.xyz;
    vec3 N = normalize(uNormalMatrix * localNormal);
    vec3 upHint = abs(N.y) < 0.999 ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0);
    vec3 T = normalize(cross(upHint, N));
    vec3 B = cross(N, T);
    vTBN = mat3(T, B, N);
    vNormal = N;
    vTexCoord = aTexCoord;
    vColor = aColor;
    vLightSpacePos = uLightSpaceMatrix * worldPos;
    gl_Position = uProjection * uView * worldPos;
}
)glsl";

constexpr const char* kLitFragmentShader = R"glsl(
#version 450 core
struct MaterialUniforms {
    vec3 baseColor;
    vec3 shadowTint;
    float specularStrength;
    float shininess;
    float metallic;
    float roughness;
    float rimStrength;
    float celSpecThreshold;
    int useVertexColor;
};

struct DirLightUniforms {
    vec3 direction;
    vec3 color;
    float intensity;
    float ambientStrength;
};

struct PointLightUniforms {
    vec3 position;
    vec3 color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
};

uniform MaterialUniforms uMaterial;
uniform DirLightUniforms uDirLight;
uniform PointLightUniforms uPointLight;
uniform sampler2D uDiffuseMap;
uniform sampler2D uShadowMap;
uniform sampler2D uNormalMap;
uniform int uUseShadows;
uniform int uHasNormalMap;
uniform vec3 uCameraPos;

uniform vec3 uFogColor;
uniform float uFogDensity;
uniform float uFogHeightFalloff;
uniform int uFogEnabled;
uniform int uStyleMode;

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoord;
in vec3 vColor;
in vec4 vLightSpacePos;
in mat3 vTBN;

out vec4 FragColor;

float ComputeShadowPCF(vec4 lightSpacePos, vec3 normal, vec3 lightDir) {
    if (uUseShadows == 0) {
        return 0.0;
    }
    vec3 projCoords = lightSpacePos.xyz / lightSpacePos.w;
    projCoords = projCoords * 0.5 + 0.5;
    if (projCoords.z > 1.0 || projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) {
        return 0.0;
    }
    float bias = max(0.004 * (1.0 - dot(normal, lightDir)), 0.001);
    vec2 texelSize = 1.0 / textureSize(uShadowMap, 0);
    float shadow = 0.0;
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            float pcfDepth = texture(uShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += (projCoords.z - bias > pcfDepth) ? 1.0 : 0.0;
        }
    }
    return shadow / 9.0;
}

void main() {
    vec3 texSample = texture(uDiffuseMap, vTexCoord).rgb;
    vec3 albedo = texSample * uMaterial.baseColor;
    if (uMaterial.useVertexColor != 0) {
        albedo *= vColor;
    }

    vec3 N = normalize(vNormal);
    if (uHasNormalMap != 0) {
        vec3 tangentNormal = texture(uNormalMap, vTexCoord).xyz * 2.0 - 1.0;
        N = normalize(vTBN * tangentNormal);
    }
    vec3 V = normalize(uCameraPos - vWorldPos);

    // Directional light (Blinn-Phong or Cel/Cartoon + PCF Shadow)
    vec3 Ld = normalize(-uDirLight.direction);
    float rawDiffD = max(dot(N, Ld), 0.0);
    float diffD = rawDiffD;
    if (uStyleMode == 1) {
        // Anime Cel Shading (crisp 3-band ramp)
        diffD = (rawDiffD > 0.55) ? 1.0 : ((rawDiffD > 0.15) ? 0.55 : 0.22);
    } else if (uStyleMode == 2) {
        // 3D Cartoon Shading (4-band vibrant ramp)
        diffD = floor(rawDiffD * 4.0) / 3.0;
    }

    vec3 Hd = normalize(Ld + V);
    float pbrPower = mix(256.0, 4.0, clamp(uMaterial.roughness, 0.02, 1.0));
    float effectiveShininess = (uStyleMode == 0) ? max(uMaterial.shininess, pbrPower) : max(uMaterial.shininess, 1.0);
    float rawSpecD = pow(max(dot(N, Hd), 0.0), effectiveShininess);
    float specD = (uStyleMode == 1) ? step(uMaterial.celSpecThreshold, rawSpecD) * 0.65 : rawSpecD;
    vec3 F0 = mix(vec3(0.04), albedo, clamp(uMaterial.metallic, 0.0, 1.0));
    vec3 fresnelD = F0 + (1.0 - F0) * pow(1.0 - max(dot(Hd, V), 0.0), 5.0);
    float shadow = ComputeShadowPCF(vLightSpacePos, N, Ld);

    vec3 ambient = uDirLight.ambientStrength * uDirLight.color * albedo;
    if (uStyleMode == 1) {
        ambient *= 1.35 * uMaterial.shadowTint;
    } else if (uStyleMode == 2) {
        ambient *= 1.35;
    }
    vec3 diffuseFactor = (uStyleMode == 0) ? (1.0 - clamp(uMaterial.metallic, 0.0, 1.0)) * albedo : albedo;
    vec3 dirDiffuse = diffD * uDirLight.color * uDirLight.intensity * diffuseFactor;
    if (uStyleMode == 1 && diffD < 0.56) {
        dirDiffuse *= uMaterial.shadowTint;
    }
    vec3 specColorD = (uStyleMode == 0) ? fresnelD : vec3(1.0);
    vec3 dirSpec = specD * uMaterial.specularStrength * specColorD * uDirLight.color * uDirLight.intensity;
    vec3 dirContribution = ambient + (1.0 - shadow * 0.75) * (dirDiffuse + dirSpec);

    // Point light (Blinn-Phong with attenuation)
    vec3 toPoint = uPointLight.position - vWorldPos;
    float dist = length(toPoint);
    vec3 Lp = toPoint / max(dist, 0.0001);
    float diffP = max(dot(N, Lp), 0.0);
    if (uStyleMode == 1) {
        diffP = (diffP > 0.4) ? 0.85 : 0.2;
    }
    vec3 Hp = normalize(Lp + V);
    float specP = pow(max(dot(N, Hp), 0.0), max(uMaterial.shininess, 1.0));

    float attenuation = 1.0 / (uPointLight.constant + uPointLight.linear * dist + uPointLight.quadratic * dist * dist);
    vec3 pointDiffuse = diffP * uPointLight.color * uPointLight.intensity * attenuation * albedo;
    vec3 pointSpec = specP * uMaterial.specularStrength * uPointLight.color * uPointLight.intensity * attenuation;

    vec3 color = dirContribution + pointDiffuse + pointSpec;

    // Anime Fresnel rim highlight
    if (uStyleMode == 1) {
        float rim = smoothstep(0.65, 0.95, 1.0 - max(dot(N, V), 0.0));
        color += rim * uMaterial.rimStrength * uDirLight.color;
    }

    if (uFogEnabled != 0) {
        float viewDist = length(uCameraPos - vWorldPos);
        float heightAtten = exp(-max(vWorldPos.y, 0.0) * max(uFogHeightFalloff, 0.0));
        float fogFactor = 1.0 - exp(-pow(viewDist * uFogDensity * mix(0.45, 1.35, heightAtten), 2.0));
        color = mix(color, uFogColor, clamp(fogFactor, 0.0, 1.0));
    }

    FragColor = vec4(color, 1.0);
}
)glsl";

constexpr const char* kPostVertexShader = R"glsl(
#version 450 core
out vec2 vUV;
void main() {
    // Attribute-less fullscreen triangle using gl_VertexID
    vec2 pos = vec2((gl_VertexID == 1) ? 3.0 : -1.0, (gl_VertexID == 2) ? 3.0 : -1.0);
    vUV = pos * 0.5 + 0.5;
    gl_Position = vec4(pos, 0.0, 1.0);
}
)glsl";

constexpr const char* kPostFragmentShader = R"glsl(
#version 450 core
in vec2 vUV;
uniform sampler2D uHdrSceneTex;
uniform sampler2D uBloomTex;
uniform int uBloomEnabled;
uniform float uBloomIntensity;
uniform float uExposure;
uniform float uVignetteStrength;
uniform float uChromaticAberration;
uniform float uFilmGrain;
uniform float uSaturation;
uniform float uContrast;
uniform int uGodRaysEnabled;
uniform float uGodRayIntensity;

out vec4 FragColor;

vec3 AcesToneMap(vec3 x) {
    const float a = 2.51;
    const float b = 0.03;
    const float c = 2.43;
    const float d = 0.59;
    const float e = 0.14;
    return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

float Hash12(vec2 p) {
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

void main() {
    vec2 centered = vUV - vec2(0.5);
    vec3 hdrColor;
    if (uChromaticAberration > 0.00001) {
        vec2 offset = centered * uChromaticAberration;
        hdrColor.r = texture(uHdrSceneTex, clamp(vUV + offset, 0.0, 1.0)).r;
        hdrColor.g = texture(uHdrSceneTex, vUV).g;
        hdrColor.b = texture(uHdrSceneTex, clamp(vUV - offset, 0.0, 1.0)).b;
    } else {
        hdrColor = texture(uHdrSceneTex, vUV).rgb;
    }

    if (uBloomEnabled != 0) {
        hdrColor += texture(uBloomTex, vUV).rgb * uBloomIntensity;
    }
    if (uGodRaysEnabled != 0 && uGodRayIntensity > 0.001) {
        vec2 sunUV = vec2(0.5, 0.82);
        vec2 rayStep = (vUV - sunUV) * (0.28 / 8.0);
        vec3 shaft = vec3(0.0);
        vec2 sampleUV = vUV;
        float weight = 1.0;
        for (int i = 0; i < 8; ++i) {
            sampleUV -= rayStep;
            vec3 s = texture(uHdrSceneTex, clamp(sampleUV, 0.0, 1.0)).rgb;
            float l = dot(s, vec3(0.2126, 0.7152, 0.0722));
            shaft += s * step(0.85, l) * weight;
            weight *= 0.84;
        }
        hdrColor += (shaft / 8.0) * uGodRayIntensity;
    }
    vec3 mapped = AcesToneMap(hdrColor * uExposure);

    // Color grading (contrast & saturation)
    mapped = clamp((mapped - 0.5) * uContrast + 0.5, 0.0, 1.0);
    float luma = dot(mapped, vec3(0.2126, 0.7152, 0.0722));
    mapped = clamp(mix(vec3(luma), mapped, uSaturation), 0.0, 1.0);

    // Subtle vignette
    float vignette = 1.0 - dot(centered, centered) * uVignetteStrength;
    mapped *= clamp(vignette, 0.0, 1.0);

    // Gamma correction
    mapped = pow(mapped, vec3(1.0 / 2.2));

    // Film grain
    if (uFilmGrain > 0.0001) {
        float grain = (Hash12(gl_FragCoord.xy) - 0.5) * uFilmGrain;
        mapped = clamp(mapped + vec3(grain), 0.0, 1.0);
    }

    FragColor = vec4(mapped, 1.0);
}
)glsl";

constexpr const char* kBloomBlurFragmentShader = R"glsl(
#version 450 core
in vec2 vUV;
uniform sampler2D uSourceTex;
uniform vec2 uTexelOffset;
uniform int uExtractBright;
uniform float uThreshold;

out vec4 FragColor;

void main() {
    if (uExtractBright != 0) {
        vec3 col = texture(uSourceTex, vUV).rgb;
        float brightness = dot(col, vec3(0.2126, 0.7152, 0.0722));
        FragColor = vec4((brightness > uThreshold) ? col : vec3(0.0), 1.0);
        return;
    }

    const float weights[5] = float[](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);
    vec3 result = texture(uSourceTex, vUV).rgb * weights[0];
    for (int i = 1; i < 5; ++i) {
        result += texture(uSourceTex, vUV + uTexelOffset * float(i)).rgb * weights[i];
        result += texture(uSourceTex, vUV - uTexelOffset * float(i)).rgb * weights[i];
    }
    FragColor = vec4(result, 1.0);
}
)glsl";

constexpr const char* kOutlineVertexShader = R"glsl(
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform float uOutlineThickness;

void main() {
    vec3 extruded = aPos + normalize(aNormal) * uOutlineThickness;
    gl_Position = uProjection * uView * uModel * vec4(extruded, 1.0);
}
)glsl";

constexpr const char* kOutlineFragmentShader = R"glsl(
#version 450 core
out vec4 FragColor;
void main() {
    FragColor = vec4(0.04, 0.04, 0.06, 1.0);
}
)glsl";

constexpr const char* kGizmoVertexShader = R"glsl(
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

constexpr const char* kGizmoFragmentShader = R"glsl(
#version 450 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)glsl";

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

    if (!litShader_.CompileFromSource(kLitVertexShader, kLitFragmentShader) ||
        !skinnedLitShader_.CompileFromSource(kSkinnedVertexShader, kLitFragmentShader) ||
        !shadowShader_.CompileFromSource(kShadowVertexShader, kShadowFragmentShader) ||
        !postProcessShader_.CompileFromSource(kPostVertexShader, kPostFragmentShader) ||
        !bloomBlurShader_.CompileFromSource(kPostVertexShader, kBloomBlurFragmentShader) ||
        !outlineShader_.CompileFromSource(kOutlineVertexShader, kOutlineFragmentShader) ||
        !gizmoShader_.CompileFromSource(kGizmoVertexShader, kGizmoFragmentShader)) {
        core::LogError("Renderer", "Failed to initialize renderer shaders.");
        Shutdown();
        return false;
    }

    if (!shadowFbo_.CreateDepthOnly(kShadowMapSize, kShadowMapSize)) {
        core::LogError("Renderer", "Failed to create shadow map FBO.");
        Shutdown();
        return false;
    }

    constexpr float kGizmoVertices[6 * 6] = {
        0.0f, 0.0f, 0.0f,  1.0f, 0.2f, 0.2f,
        1.0f, 0.0f, 0.0f,  1.0f, 0.2f, 0.2f,
        0.0f, 0.0f, 0.0f,  0.2f, 1.0f, 0.2f,
        0.0f, 1.0f, 0.0f,  0.2f, 1.0f, 0.2f,
        0.0f, 0.0f, 0.0f,  0.25f, 0.55f, 1.0f,
        0.0f, 0.0f, 1.0f,  0.25f, 0.55f, 1.0f
    };
    glGenVertexArrays(1, &gizmoVao_);
    glGenBuffers(1, &gizmoVbo_);
    glBindVertexArray(gizmoVao_);
    glBindBuffer(GL_ARRAY_BUFFER, gizmoVbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(sizeof(kGizmoVertices)), kGizmoVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<const void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<const void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenVertexArrays(1, &fullscreenVao_);

    whiteTexture_ = Texture2D::CreateSolidWhite();
    checkerTexture_ = Texture2D::CreateCheckerboard(64, 8);
    defaultNormalTexture_ = Texture2D::CreateDefaultNormalMap();
    cubeMesh_ = Mesh::CreateCube(1.0f);
    sphereMesh_ = Mesh::CreateSphere(0.5f, 24, 16);
    planeMesh_ = Mesh::CreatePlane(10.0f, 10.0f, 8);
    quadMesh_ = Mesh::CreateQuad(1.0f, 1.0f);

    if (!whiteTexture_.IsValid() || !checkerTexture_.IsValid() || !defaultNormalTexture_.IsValid() ||
        !cubeMesh_.IsValid() || !sphereMesh_.IsValid() || !planeMesh_.IsValid() || !quadMesh_.IsValid()) {
        core::LogError("Renderer", "Failed to create built-in textures or primitive meshes.");
        Shutdown();
        return false;
    }

    CheckGlErrors("Renderer::Initialize");
    initialized_ = true;
    return true;
}

void Renderer::Shutdown() {
    if (fullscreenVao_ != 0) {
        glDeleteVertexArrays(1, &fullscreenVao_);
        fullscreenVao_ = 0;
    }
    if (gizmoVbo_ != 0) {
        glDeleteBuffers(1, &gizmoVbo_);
        gizmoVbo_ = 0;
    }
    if (gizmoVao_ != 0) {
        glDeleteVertexArrays(1, &gizmoVao_);
        gizmoVao_ = 0;
    }

    quadMesh_.Shutdown();
    planeMesh_.Shutdown();
    sphereMesh_.Shutdown();
    cubeMesh_.Shutdown();
    defaultNormalTexture_.Shutdown();
    checkerTexture_.Shutdown();
    whiteTexture_.Shutdown();
    shadowFbo_.Shutdown();
    bloomPongFbo_.Shutdown();
    bloomPingFbo_.Shutdown();

    gizmoShader_.Shutdown();
    outlineShader_.Shutdown();
    bloomBlurShader_.Shutdown();
    postProcessShader_.Shutdown();
    shadowShader_.Shutdown();
    skinnedLitShader_.Shutdown();
    litShader_.Shutdown();
    initialized_ = false;
}

void Renderer::SetViewport(int width, int height) {
    if (width > 0 && height > 0) {
        viewportWidth_ = width;
        viewportHeight_ = height;
        glViewport(0, 0, width, height);
    }
}

float Renderer::GetViewportAspect() const {
    return (viewportHeight_ > 0)
               ? static_cast<float>(viewportWidth_) / static_cast<float>(viewportHeight_)
               : 1.0f;
}

void Renderer::BeginFrame(float r, float g, float b, float a) const {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

math::Mat4 Renderer::ComputeLightSpaceMatrix(const DirectionalLight& dirLight) const {
    const math::Vec3 dir = math::Normalize(dirLight.direction);
    const math::Vec3 lightPos = -dir * 12.0f;
    const math::Mat4 lightView = math::LookAt(lightPos, math::Vec3(0.0f), math::Vec3(0.0f, 1.0f, 0.0f));
    const math::Mat4 lightProj = math::Orthographic(-10.0f, 10.0f, -10.0f, 10.0f, 0.5f, 30.0f);
    return lightProj * lightView;
}

void Renderer::BeginShadowPass() {
    shadowFbo_.Bind();
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
}

void Renderer::DrawShadowCaster(const Mesh& mesh, const math::Mat4& model, const math::Mat4& lightSpaceMatrix) const {
    if (!initialized_ || !mesh.IsValid()) {
        return;
    }
    shadowShader_.Bind();
    shadowShader_.SetMat4("uLightSpaceMatrix", math::ValuePtr(lightSpaceMatrix));
    shadowShader_.SetMat4("uModel", math::ValuePtr(model));
    mesh.Draw();
    shadowShader_.Unbind();
}

void Renderer::EndShadowPass() const {
    glCullFace(GL_BACK);
    glDisable(GL_CULL_FACE);
    shadowFbo_.Unbind();
}

namespace {
void BindLitPassUniforms(
    const Shader& shader,
    const Framebuffer& shadowFbo,
    const math::Mat4& model,
    const math::Mat4& view,
    const math::Mat4& projection,
    const math::Vec3& cameraPos,
    const DirectionalLight& dirLight,
    const PointLight& pointLight,
    const math::Mat4* lightSpaceMatrix,
    const RenderEnvironmentSettings* envSettings
) {
    const math::Mat3 normalMat = math::NormalMatrix(model);
    shader.SetMat4("uModel", math::ValuePtr(model));
    shader.SetMat4("uView", math::ValuePtr(view));
    shader.SetMat4("uProjection", math::ValuePtr(projection));
    shader.SetMat3("uNormalMatrix", math::ValuePtr(normalMat));
    shader.SetVec3("uCameraPos", cameraPos.x, cameraPos.y, cameraPos.z);

    const math::Vec3 dirNorm = math::Normalize(dirLight.direction);
    shader.SetVec3("uDirLight.direction", dirNorm.x, dirNorm.y, dirNorm.z);
    shader.SetVec3("uDirLight.color", dirLight.color.x, dirLight.color.y, dirLight.color.z);
    shader.SetFloat("uDirLight.intensity", dirLight.intensity);
    shader.SetFloat("uDirLight.ambientStrength", dirLight.ambientStrength);

    shader.SetVec3("uPointLight.position", pointLight.position.x, pointLight.position.y, pointLight.position.z);
    shader.SetVec3("uPointLight.color", pointLight.color.x, pointLight.color.y, pointLight.color.z);
    shader.SetFloat("uPointLight.intensity", pointLight.intensity);
    shader.SetFloat("uPointLight.constant", pointLight.constant);
    shader.SetFloat("uPointLight.linear", pointLight.linear);
    shader.SetFloat("uPointLight.quadratic", pointLight.quadratic);

    if (lightSpaceMatrix != nullptr && shadowFbo.IsValid()) {
        shader.SetMat4("uLightSpaceMatrix", math::ValuePtr(*lightSpaceMatrix));
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, shadowFbo.GetDepthAttachmentId());
        shader.SetInt("uShadowMap", 1);
        shader.SetInt("uUseShadows", 1);
    } else {
        const math::Mat4 id = math::IdentityMat4();
        shader.SetMat4("uLightSpaceMatrix", math::ValuePtr(id));
        shader.SetInt("uUseShadows", 0);
    }

    const RenderEnvironmentSettings defaultEnv{};
    const RenderEnvironmentSettings& env = envSettings ? *envSettings : defaultEnv;
    shader.SetVec3("uFogColor", env.fogColor.x, env.fogColor.y, env.fogColor.z);
    shader.SetFloat("uFogDensity", env.fogDensity);
    shader.SetFloat("uFogHeightFalloff", env.fogHeightFalloff);
    shader.SetInt("uFogEnabled", env.fogEnabled ? 1 : 0);
    shader.SetInt("uStyleMode", static_cast<int>(env.style));
}
}  // namespace

void Renderer::DrawMesh(
    const Mesh& mesh,
    const Material& material,
    const math::Mat4& model,
    const math::Mat4& view,
    const math::Mat4& projection,
    const math::Vec3& cameraPos,
    const DirectionalLight& dirLight,
    const PointLight& pointLight,
    const math::Mat4* lightSpaceMatrix,
    const RenderEnvironmentSettings* envSettings
) const {
    if (!initialized_ || !mesh.IsValid() || material.shader == nullptr || !material.shader->IsValid()) {
        return;
    }

    material.Bind(whiteTexture_, &defaultNormalTexture_);
    BindLitPassUniforms(
        *material.shader, shadowFbo_, model, view, projection, cameraPos,
        dirLight, pointLight, lightSpaceMatrix, envSettings);

    mesh.Draw();
    material.shader->Unbind();
    CheckGlErrors("Renderer::DrawMesh");
}

void Renderer::DrawSkinnedMesh(
    const SkinnedMesh& mesh,
    const Material& material,
    const std::vector<math::Mat4>& bonePalette,
    const math::Mat4& model,
    const math::Mat4& view,
    const math::Mat4& projection,
    const math::Vec3& cameraPos,
    const DirectionalLight& dirLight,
    const PointLight& pointLight,
    const math::Mat4* lightSpaceMatrix,
    const RenderEnvironmentSettings* envSettings
) const {
    if (!initialized_ || !mesh.IsValid() || !skinnedLitShader_.IsValid()) {
        return;
    }

    Material skinnedMat = material;
    skinnedMat.shader = &skinnedLitShader_;
    skinnedMat.Bind(whiteTexture_, &defaultNormalTexture_);

    const std::size_t uploadCount = std::min<std::size_t>(bonePalette.size(), kMaxSkeletonBones);
    const math::Mat4 identity = math::IdentityMat4();
    for (std::size_t i = 0; i < static_cast<std::size_t>(kMaxSkeletonBones); ++i) {
        const std::string uniformName = "uBoneMatrices[" + std::to_string(i) + "]";
        const math::Mat4& m = (i < uploadCount) ? bonePalette[i] : identity;
        skinnedLitShader_.SetMat4(uniformName.c_str(), math::ValuePtr(m));
    }

    BindLitPassUniforms(
        skinnedLitShader_, shadowFbo_, model, view, projection, cameraPos,
        dirLight, pointLight, lightSpaceMatrix, envSettings);

    mesh.Draw();
    skinnedLitShader_.Unbind();
    CheckGlErrors("Renderer::DrawSkinnedMesh");
}

void Renderer::ApplyPostProcess(
    unsigned int hdrColorTextureId,
    const Framebuffer& targetFbo,
    const RenderEnvironmentSettings& settings
) const {
    if (!initialized_ || hdrColorTextureId == 0 || !targetFbo.IsValid()) {
        return;
    }

    glDisable(GL_DEPTH_TEST);

    // Half-resolution bloom bright-pass + separable Gaussian blur (VRAM-friendly for 4 GB RTX 3050)
    unsigned int bloomTexId = whiteTexture_.GetId();
    if (settings.bloomEnabled && bloomBlurShader_.IsValid()) {
        const int halfW = std::max(1, targetFbo.GetWidth() / 2);
        const int halfH = std::max(1, targetFbo.GetHeight() / 2);
        auto& ping = const_cast<Framebuffer&>(bloomPingFbo_);
        auto& pong = const_cast<Framebuffer&>(bloomPongFbo_);
        if (ping.Resize(halfW, halfH) && pong.Resize(halfW, halfH)) {
            if (!ping.IsHdr()) {
                ping.Create(halfW, halfH, true);
                pong.Create(halfW, halfH, true);
            }

            // 1. Bright pass -> ping
            ping.Bind();
            glClear(GL_COLOR_BUFFER_BIT);
            bloomBlurShader_.Bind();
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, hdrColorTextureId);
            bloomBlurShader_.SetInt("uSourceTex", 0);
            bloomBlurShader_.SetInt("uExtractBright", 1);
            bloomBlurShader_.SetFloat("uThreshold", settings.bloomThreshold);
            glBindVertexArray(fullscreenVao_);
            glDrawArrays(GL_TRIANGLES, 0, 3);

            // 2. Horizontal + Vertical Gaussian blur passes
            bloomBlurShader_.SetInt("uExtractBright", 0);
            const float dx = 1.0f / static_cast<float>(halfW);
            const float dy = 1.0f / static_cast<float>(halfH);
            for (int pass = 0; pass < 2; ++pass) {
                pong.Bind();
                glBindTexture(GL_TEXTURE_2D, ping.GetColorAttachmentId());
                glUniform2f(glGetUniformLocation(bloomBlurShader_.GetId(), "uTexelOffset"), dx, 0.0f);
                glDrawArrays(GL_TRIANGLES, 0, 3);

                ping.Bind();
                glBindTexture(GL_TEXTURE_2D, pong.GetColorAttachmentId());
                glUniform2f(glGetUniformLocation(bloomBlurShader_.GetId(), "uTexelOffset"), 0.0f, dy);
                glDrawArrays(GL_TRIANGLES, 0, 3);
            }
            glBindVertexArray(0);
            bloomBlurShader_.Unbind();
            ping.Unbind();
            bloomTexId = ping.GetColorAttachmentId();
        }
    }

    targetFbo.Bind();
    glClear(GL_COLOR_BUFFER_BIT);

    postProcessShader_.Bind();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hdrColorTextureId);
    postProcessShader_.SetInt("uHdrSceneTex", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, bloomTexId);
    postProcessShader_.SetInt("uBloomTex", 1);
    postProcessShader_.SetInt("uBloomEnabled", settings.bloomEnabled ? 1 : 0);
    postProcessShader_.SetFloat("uBloomIntensity", settings.bloomIntensity);
    postProcessShader_.SetFloat("uExposure", settings.exposure);
    postProcessShader_.SetFloat("uVignetteStrength", settings.vignetteStrength);
    postProcessShader_.SetFloat("uChromaticAberration", settings.chromaticAberration);
    postProcessShader_.SetFloat("uFilmGrain", settings.filmGrain);
    postProcessShader_.SetFloat("uSaturation", settings.saturation);
    postProcessShader_.SetFloat("uContrast", settings.contrast);
    postProcessShader_.SetInt("uGodRaysEnabled", settings.godRaysEnabled ? 1 : 0);
    postProcessShader_.SetFloat("uGodRayIntensity", settings.godRayIntensity);

    glBindVertexArray(fullscreenVao_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    postProcessShader_.Unbind();
    glEnable(GL_DEPTH_TEST);
    targetFbo.Unbind();
    CheckGlErrors("Renderer::ApplyPostProcess");
}

void Renderer::DrawGizmoAxes(
    const math::Vec3& worldPosition,
    const math::Mat4& view,
    const math::Mat4& projection,
    float axisLength
) const {
    if (!initialized_ || gizmoVao_ == 0 || !gizmoShader_.IsValid()) {
        return;
    }

    math::Mat4 model = math::Translate(math::IdentityMat4(), worldPosition);
    model = math::Scale(model, math::Vec3(axisLength));
    const math::Mat4 mvp = projection * view * model;

    glDisable(GL_DEPTH_TEST);
    glLineWidth(2.5f);
    gizmoShader_.Bind();
    gizmoShader_.SetMat4("uMVP", math::ValuePtr(mvp));
    glBindVertexArray(gizmoVao_);
    glDrawArrays(GL_LINES, 0, 6);
    glBindVertexArray(0);
    gizmoShader_.Unbind();
    glLineWidth(1.0f);
    glEnable(GL_DEPTH_TEST);
}

void Renderer::DrawOutline(
    const Mesh& mesh,
    const math::Mat4& model,
    const math::Mat4& view,
    const math::Mat4& projection,
    float thickness
) const {
    if (!initialized_ || !mesh.IsValid() || !outlineShader_.IsValid()) {
        return;
    }

    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    outlineShader_.Bind();
    outlineShader_.SetMat4("uModel", math::ValuePtr(model));
    outlineShader_.SetMat4("uView", math::ValuePtr(view));
    outlineShader_.SetMat4("uProjection", math::ValuePtr(projection));
    outlineShader_.SetFloat("uOutlineThickness", thickness);
    mesh.Draw();
    outlineShader_.Unbind();
    glCullFace(GL_BACK);
    glDisable(GL_CULL_FACE);
}

}  // namespace frameflow::renderer
