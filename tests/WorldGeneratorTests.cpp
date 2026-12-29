#include "Procedural/WorldGenerator.hpp"

#include <cassert>
#include <iostream>

int main() {
    {
        frameflow::scene::Scene scene;
        frameflow::video::Timeline timeline;
        const auto res = frameflow::procedural::WorldGenerator::GenerateEnvironmentPreset(
            scene, &timeline, frameflow::procedural::EnvironmentPreset::SurvivalCamp, 42u);
        assert(!res.createdObjects.empty());
        assert(res.heroRig.rootId != frameflow::scene::kInvalidObjectId);
        assert(!res.heroClip.GetTracks().empty());
        assert(!timeline.GetTracks().empty());
        assert(scene.FindObjectByName("CampfireLogA") != nullptr);
    }

    {
        frameflow::scene::Scene cityScene;
        const auto city = frameflow::procedural::WorldGenerator::GenerateEnvironmentPreset(
            cityScene, nullptr, frameflow::procedural::EnvironmentPreset::AbandonedCity, 777u);
        assert(city.createdObjects.size() >= 10);
        assert(cityScene.FindObjectByName("RoadSegment") != nullptr);
    }

    std::cout << "[PASS] WorldGeneratorTests passed." << std::endl;
    return 0;
}
