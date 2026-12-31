#include "Procedural/WorldGenerator.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::procedural {

namespace {
scene::ObjectId SpawnBox(
    scene::Scene& scene,
    const std::string& name,
    const math::Vec3& pos,
    const math::Vec3& scale,
    const math::Vec3& color,
    float rotYDeg = 0.0f
) {
    const auto id = scene.CreateObject(name);
    if (auto* obj = scene.FindObject(id)) {
        obj->transform.SetPosition(pos);
        obj->transform.SetScale(scale);
        obj->transform.SetRotationDegrees({0.0f, rotYDeg, 0.0f});
        obj->render.meshType = scene::PrimitiveMeshType::Cube;
        obj->render.baseColor = color;
        obj->render.specularStrength = 0.2f;
        obj->render.shininess = 16.0f;
        obj->render.useVertexColor = false;
    }
    return id;
}
}  // namespace

std::vector<scene::ObjectId> WorldGenerator::GenerateVegetation(
    scene::Scene& scene,
    std::uint32_t seed,
    int treeCount,
    float radius
) {
    std::vector<scene::ObjectId> ids;
    SeededRng rng(seed);
    const int count = std::max(0, treeCount);
    const float r = std::max(2.0f, radius);

    for (int i = 0; i < count; ++i) {
        const float x = rng.NextRange(-r, r);
        const float z = rng.NextRange(-r, r);
        // Keep origin clearing open for hero/camera
        if (std::abs(x) < 2.2f && std::abs(z) < 2.2f) {
            continue;
        }
        const float trunkH = rng.NextRange(1.6f, 2.8f);
        const auto trunkId = SpawnBox(
            scene,
            "TreeTrunk_" + std::to_string(i),
            {x, trunkH * 0.5f, z},
            {0.42f, trunkH, 0.42f},
            {0.38f, 0.24f, 0.14f}
        );
        const auto canopyId = SpawnBox(
            scene,
            "TreeCanopy_" + std::to_string(i),
            {x, trunkH + 0.65f, z},
            {1.65f, 1.35f, 1.65f},
            {0.18f, rng.NextRange(0.45f, 0.62f), 0.20f}
        );
        ids.push_back(trunkId);
        ids.push_back(canopyId);
    }
    return ids;
}

std::vector<scene::ObjectId> WorldGenerator::GenerateRoadSegment(
    scene::Scene& scene,
    const math::Vec3& start,
    const math::Vec3& end,
    float width
) {
    std::vector<scene::ObjectId> ids;
    const math::Vec3 delta = end - start;
    const float length = math::Length(delta);
    if (length < 0.05f) {
        return ids;
    }

    const math::Vec3 mid = (start + end) * 0.5f;
    const float yawDeg = math::Degrees(std::atan2(delta.x, delta.z));
    ids.push_back(SpawnBox(
        scene,
        "RoadSegment",
        {mid.x, mid.y + 0.02f, mid.z},
        {std::max(0.5f, width), 0.06f, length},
        {0.16f, 0.17f, 0.19f},
        yawDeg
    ));
    return ids;
}

std::vector<scene::ObjectId> WorldGenerator::GenerateBuilding(
    scene::Scene& scene,
    const math::Vec3& basePosition,
    const math::Vec3& dimensions,
    const math::Vec3& wallColor,
    const std::string& namePrefix
) {
    std::vector<scene::ObjectId> ids;
    const float w = std::max(1.0f, dimensions.x);
    const float h = std::max(1.5f, dimensions.y);
    const float d = std::max(1.0f, dimensions.z);

    ids.push_back(SpawnBox(
        scene,
        namePrefix + "_Body",
        {basePosition.x, basePosition.y + h * 0.5f, basePosition.z},
        {w, h, d},
        wallColor
    ));
    ids.push_back(SpawnBox(
        scene,
        namePrefix + "_Roof",
        {basePosition.x, basePosition.y + h + 0.15f, basePosition.z},
        {w + 0.25f, 0.30f, d + 0.25f},
        wallColor * 0.65f
    ));
    return ids;
}

std::vector<scene::ObjectId> WorldGenerator::GenerateCityGrid(
    scene::Scene& scene,
    std::uint32_t seed,
    int gridX,
    int gridZ,
    float blockSpacing
) {
    std::vector<scene::ObjectId> ids;
    SeededRng rng(seed);
    const int nx = std::max(1, gridX);
    const int nz = std::max(1, gridZ);
    const float spacing = std::max(4.0f, blockSpacing);

    // Main cross-roads
    const float spanX = static_cast<float>(nx) * spacing;
    const float spanZ = static_cast<float>(nz) * spacing;
    auto r1 = GenerateRoadSegment(scene, {-spanX * 0.5f, 0.0f, 0.0f}, {spanX * 0.5f, 0.0f, 0.0f}, 2.8f);
    auto r2 = GenerateRoadSegment(scene, {0.0f, 0.0f, -spanZ * 0.5f}, {0.0f, 0.0f, spanZ * 0.5f}, 2.8f);
    ids.insert(ids.end(), r1.begin(), r1.end());
    ids.insert(ids.end(), r2.begin(), r2.end());

    for (int ix = 0; ix < nx; ++ix) {
        for (int iz = 0; iz < nz; ++iz) {
            const float cx = (static_cast<float>(ix) - 0.5f * static_cast<float>(nx - 1)) * spacing;
            const float cz = (static_cast<float>(iz) - 0.5f * static_cast<float>(nz - 1)) * spacing;
            if (std::abs(cx) < 2.5f || std::abs(cz) < 2.5f) {
                continue;
            }
            const float h = rng.NextRange(3.5f, 10.5f);
            const float shade = rng.NextRange(0.28f, 0.48f);
            auto b = GenerateBuilding(
                scene,
                {cx, 0.0f, cz},
                {rng.NextRange(2.4f, 3.6f), h, rng.NextRange(2.4f, 3.6f)},
                {shade, shade * 0.98f, shade * 1.04f},
                "CityBldg_" + std::to_string(ix) + "_" + std::to_string(iz)
            );
            ids.insert(ids.end(), b.begin(), b.end());
        }
    }
    return ids;
}

GeneratedWorldResult WorldGenerator::GenerateEnvironmentPreset(
    scene::Scene& scene,
    video::Timeline* optionalTimeline,
    EnvironmentPreset preset,
    std::uint32_t seed
) {
    GeneratedWorldResult result;

    switch (preset) {
        case EnvironmentPreset::SurvivalCamp: {
            // Campfire + Torch point light + Pine trees + Block hero
            result.createdObjects.push_back(SpawnBox(
                scene, "CampfireLogA", {1.5f, 0.12f, -1.2f}, {0.75f, 0.18f, 0.18f}, {0.32f, 0.19f, 0.10f}, 35.0f));
            result.createdObjects.push_back(SpawnBox(
                scene, "CampfireLogB", {1.5f, 0.12f, -1.2f}, {0.75f, 0.18f, 0.18f}, {0.32f, 0.19f, 0.10f}, -55.0f));
            result.createdObjects.push_back(SpawnBox(
                scene, "TorchEmber", {1.5f, 0.30f, -1.2f}, {0.22f, 0.28f, 0.22f}, {1.0f, 0.55f, 0.15f}, 0.0f));

            auto trees = GenerateVegetation(scene, seed, 14, 14.0f);
            result.createdObjects.insert(result.createdObjects.end(), trees.begin(), trees.end());

            scene.GetPointLight().position = {1.5f, 0.95f, -1.2f};
            scene.GetPointLight().color = {1.0f, 0.62f, 0.24f};
            scene.GetPointLight().intensity = 2.8f;

            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"Survivor", {0.0f, 0.0f, 0.0f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::WalkCycle, 2.0f);
            break;
        }

        case EnvironmentPreset::ForestBiome: {
            auto trees = GenerateVegetation(scene, seed, 24, 18.0f);
            result.createdObjects.insert(result.createdObjects.end(), trees.begin(), trees.end());
            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"Ranger", {0.0f, 0.0f, 0.0f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::IdleWave, 2.0f);
            break;
        }

        case EnvironmentPreset::AbandonedCity: {
            auto city = GenerateCityGrid(scene, seed, 4, 4, 7.5f);
            result.createdObjects.insert(result.createdObjects.end(), city.begin(), city.end());
            auto overgrown = GenerateVegetation(scene, seed + 99u, 8, 12.0f);
            result.createdObjects.insert(result.createdObjects.end(), overgrown.begin(), overgrown.end());
            scene.GetDirectionalLight().intensity = 0.72f;
            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"Scavenger", {0.0f, 0.0f, 1.5f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::SprintCycle, 1.5f);
            break;
        }

        case EnvironmentPreset::DesertOutpost: {
            auto tower = GenerateBuilding(scene, {3.5f, 0.0f, -3.5f}, {2.5f, 5.5f, 2.5f}, {0.76f, 0.66f, 0.48f}, "OutpostTower");
            result.createdObjects.insert(result.createdObjects.end(), tower.begin(), tower.end());
            auto road = GenerateRoadSegment(scene, {-8.0f, 0.0f, 0.0f}, {8.0f, 0.0f, 0.0f}, 2.2f);
            result.createdObjects.insert(result.createdObjects.end(), road.begin(), road.end());
            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"Nomad", {0.0f, 0.0f, 0.0f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::MineSwing, 1.8f);
            break;
        }

        case EnvironmentPreset::CherryBlossomShrine: {
            // Torii gate pillars + crossbeam + pink blossom trees + warm sunset light
            result.createdObjects.push_back(SpawnBox(
                scene, "ToriiPillarL", {-1.6f, 1.8f, -3.0f}, {0.32f, 3.6f, 0.32f}, {0.78f, 0.16f, 0.14f}));
            result.createdObjects.push_back(SpawnBox(
                scene, "ToriiPillarR", {1.6f, 1.8f, -3.0f}, {0.32f, 3.6f, 0.32f}, {0.78f, 0.16f, 0.14f}));
            result.createdObjects.push_back(SpawnBox(
                scene, "ToriiTopBeam", {0.0f, 3.75f, -3.0f}, {4.4f, 0.35f, 0.45f}, {0.82f, 0.18f, 0.16f}));
            result.createdObjects.push_back(SpawnBox(
                scene, "ToriiSubBeam", {0.0f, 3.05f, -3.0f}, {3.6f, 0.22f, 0.30f}, {0.72f, 0.15f, 0.14f}));

            SeededRng rng(seed);
            for (int i = 0; i < 12; ++i) {
                const float x = rng.NextRange(-12.0f, 12.0f);
                const float z = rng.NextRange(-12.0f, 12.0f);
                if (std::abs(x) < 2.6f && std::abs(z) < 4.0f) continue;
                result.createdObjects.push_back(SpawnBox(
                    scene, "SakuraTrunk_" + std::to_string(i), {x, 1.1f, z}, {0.36f, 2.2f, 0.36f}, {0.34f, 0.22f, 0.18f}));
                result.createdObjects.push_back(SpawnBox(
                    scene, "SakuraBlossom_" + std::to_string(i), {x, 2.6f, z}, {2.1f, 1.4f, 2.1f}, {0.96f, 0.62f, 0.78f}));
            }

            scene.GetDirectionalLight().color = {1.0f, 0.78f, 0.68f};
            scene.GetDirectionalLight().intensity = 1.2f;
            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"ShrineTraveler", {0.0f, 0.0f, 0.5f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::IdleWave, 2.0f);
            break;
        }

        case EnvironmentPreset::ZombieApocalypseStreet: {
            auto city = GenerateCityGrid(scene, seed, 4, 4, 7.5f);
            result.createdObjects.insert(result.createdObjects.end(), city.begin(), city.end());
            // Street barricades & abandoned vehicle hulls
            result.createdObjects.push_back(SpawnBox(
                scene, "RoadBarricadeA", {-1.2f, 0.45f, -2.5f}, {2.4f, 0.9f, 0.45f}, {0.42f, 0.36f, 0.24f}, 14.0f));
            result.createdObjects.push_back(SpawnBox(
                scene, "AbandonedVehicle", {2.2f, 0.65f, -4.5f}, {1.9f, 1.3f, 3.8f}, {0.24f, 0.28f, 0.25f}, -22.0f));
            scene.GetDirectionalLight().color = {0.70f, 0.76f, 0.82f};
            scene.GetDirectionalLight().intensity = 0.58f;
            scene.GetPointLight().position = {-1.2f, 1.6f, -2.5f};
            scene.GetPointLight().color = {0.95f, 0.35f, 0.18f};
            scene.GetPointLight().intensity = 2.4f;
            result.heroRig = BlockCharacterBuilder::SpawnIntoScene(scene, {"SurvivorScout", {0.0f, 0.0f, 1.5f}});
            result.heroClip = BlockCharacterBuilder::BuildAnimationClip(
                result.heroRig, BlockAnimationPreset::SprintCycle, 1.4f);
            break;
        }
    }

    if (optionalTimeline != nullptr) {
        const auto animTrackId = optionalTimeline->AddTrack("HeroAnimation", video::TrackType::Animation);
        optionalTimeline->AddClip(animTrackId, "HeroAction", 0.0f, 4.0f);
    }

    return result;
}

}  // namespace frameflow::procedural
