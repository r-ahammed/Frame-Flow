#pragma once

#include "Animation/Animation.hpp"
#include "Animation/Skeleton.hpp"
#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

#include <string>

namespace frameflow::procedural {

enum class CartoonAnimationPreset {
    BouncyWalk = 0,
    ComedicJump,
    VictoryDance
};

struct CartoonCharacterRig {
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
 * @brief Procedurally constructs a 3D cartoon character with exaggerated
 *        proportions (oversized head, rounded limbs) and squash-and-stretch clips.
 */
class CartoonCharacterBuilder {
public:
    static CartoonCharacterRig SpawnIntoScene(
        scene::Scene& scene,
        const std::string& name = "ToonyHero",
        const math::Vec3& spawnPosition = {0.0f, 0.0f, 0.0f}
    );

    static animation::AnimationClip BuildAnimationClip(
        const CartoonCharacterRig& rig,
        CartoonAnimationPreset preset,
        float durationSeconds = 1.6f
    );
};

}  // namespace frameflow::procedural
