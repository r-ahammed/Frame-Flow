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

    {
        frameflow::scene::Scene shrineScene;
        const auto shrine = frameflow::procedural::WorldGenerator::GenerateEnvironmentPreset(
            shrineScene, nullptr, frameflow::procedural::EnvironmentPreset::CherryBlossomShrine, 123u);
        assert(shrineScene.FindObjectByName("ToriiTopBeam") != nullptr);
        assert(!shrine.createdObjects.empty());
    }

    {
        frameflow::scene::Scene apocScene;
        const auto apoc = frameflow::procedural::WorldGenerator::GenerateEnvironmentPreset(
            apocScene, nullptr, frameflow::procedural::EnvironmentPreset::ZombieApocalypseStreet, 456u);
        assert(apocScene.FindObjectByName("RoadBarricadeA") != nullptr);
        assert(apocScene.FindObjectByName("AbandonedVehicle") != nullptr);
        assert(!apoc.createdObjects.empty());
    }

    std::cout << "[PASS] WorldGeneratorTests passed." << std::endl;
    return 0;
}
