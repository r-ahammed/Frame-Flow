#pragma once

#include "Animation/Animation.hpp"
#include "Procedural/BlockCharacter.hpp"
#include "Procedural/Noise.hpp"
#include "Scene/Scene.hpp"
#include "Video/Timeline.hpp"

#include <cstdint>
#include <vector>

namespace frameflow::procedural {

enum class EnvironmentPreset {
    SurvivalCamp = 0,
    ForestBiome,
    AbandonedCity,
    DesertOutpost,
    CherryBlossomShrine,
    ZombieApocalypseStreet
};

struct GeneratedWorldResult {
    std::vector<scene::ObjectId> createdObjects;
    BlockCharacterRig heroRig;
    animation::AnimationClip heroClip;
};

/**
 * @brief Procedural world, vegetation, road, city, and survival-story
 *        generators producing editable SceneObjects, lights, rigs, and timelines.
 */
class WorldGenerator {
public:
    static std::vector<scene::ObjectId> GenerateVegetation(
        scene::Scene& scene,
        std::uint32_t seed,
        int treeCount,
        float radius
    );

    static std::vector<scene::ObjectId> GenerateRoadSegment(
        scene::Scene& scene,
        const math::Vec3& start,
        const math::Vec3& end,
        float width = 3.0f
    );

    static std::vector<scene::ObjectId> GenerateBuilding(
        scene::Scene& scene,
        const math::Vec3& basePosition,
        const math::Vec3& dimensions,
        const math::Vec3& wallColor,
        const std::string& namePrefix = "Building"
    );

    static std::vector<scene::ObjectId> GenerateCityGrid(
        scene::Scene& scene,
        std::uint32_t seed,
        int gridX = 3,
        int gridZ = 3,
        float blockSpacing = 8.0f
    );

    static GeneratedWorldResult GenerateEnvironmentPreset(
        scene::Scene& scene,
        video::Timeline* optionalTimeline,
        EnvironmentPreset preset,
        std::uint32_t seed = 1337u
    );
};

}  // namespace frameflow::procedural
