#pragma once

#include "Core/Math.hpp"
#include "Procedural/Noise.hpp"
#include "Scene/Scene.hpp"

#include <cstdint>
#include <vector>

namespace frameflow::procedural {

struct DebrisPiece {
    scene::ObjectId objectId = scene::kInvalidObjectId;
    math::Vec3 velocity{0.0f};
    math::Vec3 angularVelocityDeg{0.0f};
    float halfExtent = 0.15f;
    float age = 0.0f;
    bool settled = false;
};

struct FractureConfig {
    math::Vec3 impactOrigin{0.0f, 1.0f, 0.0f};
    math::Vec3 baseColor{0.48f, 0.44f, 0.40f};
    int pieceCount = 12;
    float explosionSpeed = 5.5f;
    float gravity = -9.81f;
    float restitution = 0.35f;
    float floorY = 0.0f;
    float minScale = 0.16f;
    float maxScale = 0.40f;
    std::uint32_t seed = 1337u;
};

/**
 * @brief Procedural fracture and ballistic debris physics system creating
 *        editable SceneObject chunks with gravity, spin, and ground bounce.
 */
class FractureDebrisSystem {
public:
    void TriggerFracture(scene::Scene& scene, const FractureConfig& config);
    void Update(scene::Scene& scene, float deltaSeconds);
    void Clear(scene::Scene& scene);

    const std::vector<DebrisPiece>& GetPieces() const noexcept { return pieces_; }
    std::size_t GetActiveCount() const noexcept;

private:
    FractureConfig config_{};
    std::vector<DebrisPiece> pieces_;
};

}  // namespace frameflow::procedural
