#include "Procedural/DestructionEffects.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::procedural {

void FractureDebrisSystem::TriggerFracture(scene::Scene& scene, const FractureConfig& config) {
    config_ = config;
    SeededRng rng(config.seed);
    const int count = std::max(1, config.pieceCount);
    pieces_.reserve(pieces_.size() + static_cast<std::size_t>(count));

    for (int i = 0; i < count; ++i) {
        const float scale = rng.NextRange(config.minScale, std::max(config.minScale, config.maxScale));
        const math::Vec3 offset{
            rng.NextRange(-0.35f, 0.35f),
            rng.NextRange(-0.15f, 0.45f),
            rng.NextRange(-0.35f, 0.35f)
        };

        const auto id = scene.CreateObject("Debris_" + std::to_string(pieces_.size()));
        if (auto* obj = scene.FindObject(id)) {
            obj->transform.SetPosition(config.impactOrigin + offset);
            obj->transform.SetScale({scale, scale * rng.NextRange(0.7f, 1.2f), scale});
            obj->render.meshType = scene::PrimitiveMeshType::Cube;
            obj->render.baseColor = config.baseColor * rng.NextRange(0.82f, 1.12f);
            obj->render.specularStrength = 0.25f;
            obj->render.shininess = 16.0f;
            obj->render.useVertexColor = false;
        }

        math::Vec3 dir = offset;
        if (math::LengthSquared(dir) < 1e-4f) {
            dir = {0.0f, 1.0f, 0.0f};
        } else {
            dir = math::Normalize(dir);
        }
        dir.y = std::fabs(dir.y) + 0.55f;
        dir = math::Normalize(dir);

        DebrisPiece piece;
        piece.objectId = id;
        piece.velocity = dir * (config.explosionSpeed * rng.NextRange(0.6f, 1.3f));
        piece.angularVelocityDeg = {
            rng.NextRange(-260.0f, 260.0f),
            rng.NextRange(-260.0f, 260.0f),
            rng.NextRange(-260.0f, 260.0f)
        };
        piece.halfExtent = scale * 0.5f;
        pieces_.push_back(piece);
    }
}

void FractureDebrisSystem::Update(scene::Scene& scene, float deltaSeconds) {
    if (deltaSeconds <= 0.0f) {
        return;
    }

    for (auto& piece : pieces_) {
        if (piece.settled) {
            continue;
        }

        auto* obj = scene.FindObject(piece.objectId);
        if (obj == nullptr) {
            piece.settled = true;
            continue;
        }

        piece.age += deltaSeconds;
        piece.velocity.y += config_.gravity * deltaSeconds;

        math::Vec3 pos = obj->transform.GetPosition() + piece.velocity * deltaSeconds;
        math::Vec3 rot = obj->transform.GetRotationDegrees() + piece.angularVelocityDeg * deltaSeconds;

        const float minY = config_.floorY + piece.halfExtent;
        if (pos.y <= minY) {
            pos.y = minY;
            if (std::fabs(piece.velocity.y) < 0.45f) {
                piece.velocity = {0.0f, 0.0f, 0.0f};
                piece.angularVelocityDeg = {0.0f, 0.0f, 0.0f};
                piece.settled = true;
            } else {
                piece.velocity.y = -piece.velocity.y * config_.restitution;
                piece.velocity.x *= 0.65f;
                piece.velocity.z *= 0.65f;
                piece.angularVelocityDeg *= 0.55f;
            }
        }

        obj->transform.SetPosition(pos);
        obj->transform.SetRotationDegrees(rot);
    }
}

void FractureDebrisSystem::Clear(scene::Scene& scene) {
    for (const auto& piece : pieces_) {
        scene.DestroyObject(piece.objectId);
    }
    pieces_.clear();
}

std::size_t FractureDebrisSystem::GetActiveCount() const noexcept {
    std::size_t active = 0;
    for (const auto& piece : pieces_) {
        if (!piece.settled) {
            ++active;
        }
    }
    return active;
}

}  // namespace frameflow::procedural
