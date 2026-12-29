#pragma once

#include "Animation/Animation.hpp"
#include "Animation/Skeleton.hpp"
#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

#include <string>

namespace frameflow::procedural {

enum class BlockAnimationPreset {
    WalkCycle,
    IdleWave,
    MineSwing,
    SprintCycle
};

struct BlockCharacterAppearance {
    std::string name = "BlockHero";
    math::Vec3 spawnPosition{0.0f, 0.0f, 0.0f};
    math::Vec3 headColor{0.88f, 0.72f, 0.58f};
    math::Vec3 torsoColor{0.18f, 0.62f, 0.74f};
    math::Vec3 armColor{0.85f, 0.68f, 0.55f};
    math::Vec3 legColor{0.22f, 0.24f, 0.55f};
};

struct BlockCharacterRig {
    scene::ObjectId rootId = scene::kInvalidObjectId;
    scene::ObjectId torsoId = scene::kInvalidObjectId;
    scene::ObjectId headId = scene::kInvalidObjectId;
    scene::ObjectId leftArmId = scene::kInvalidObjectId;
    scene::ObjectId rightArmId = scene::kInvalidObjectId;
    scene::ObjectId leftLegId = scene::kInvalidObjectId;
    scene::ObjectId rightLegId = scene::kInvalidObjectId;
    animation::Skeleton skeleton;
};

/**
 * @brief Procedurally constructs a 6-part articulated Minecraft-style character
 *        rig and reusable character animation clips (Projects 91 & 93).
 */
class BlockCharacterBuilder {
public:
    static BlockCharacterRig SpawnIntoScene(
        scene::Scene& scene,
        const BlockCharacterAppearance& appearance = {}
    );

    static animation::AnimationClip BuildAnimationClip(
        const BlockCharacterRig& rig,
        BlockAnimationPreset preset,
        float durationSeconds = 2.0f
    );
};

}  // namespace frameflow::procedural
