#pragma once

#include "Core/Math.hpp"
#include "Scene/TransformComponent.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::scene {

using ObjectId = uint64_t;
inline constexpr ObjectId kInvalidObjectId = 0;

enum class PrimitiveMeshType {
    None = 0,
    Cube,
    Sphere,
    Plane,
    Quad
};

struct RenderComponent {
    bool visible = true;
    PrimitiveMeshType meshType = PrimitiveMeshType::None;
    math::Vec3 baseColor{1.0f, 1.0f, 1.0f};
    math::Vec3 shadowTint{0.72f, 0.74f, 0.92f};
    float specularStrength = 0.5f;
    float shininess = 32.0f;
    float metallic = 0.0f;
    float roughness = 0.45f;
    float rimStrength = 0.35f;
    float celSpecThreshold = 0.45f;
    bool useVertexColor = true;
    bool useCheckerTexture = false;
};

struct SceneObject {
    ObjectId id = kInvalidObjectId;
    std::string name;
    bool enabled = true;

    TransformComponent transform;
    RenderComponent render;

    ObjectId parentId = kInvalidObjectId;
    std::vector<ObjectId> childrenIds;
};

}  // namespace frameflow::scene
