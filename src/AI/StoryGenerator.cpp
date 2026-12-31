#include "AI/StoryGenerator.hpp"
#include "Core/Logger.hpp"
#include "Procedural/WorldGenerator.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>

namespace frameflow::ai {

namespace {

using json = nlohmann::json;

std::string ToLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

const char* StyleToString(renderer::VisualStyle style) {
    switch (style) {
        case renderer::VisualStyle::RealisticLit:   return "RealisticLit";
        case renderer::VisualStyle::AnimeCel:       return "AnimeCel";
        case renderer::VisualStyle::Cartoon3D:      return "Cartoon3D";
        case renderer::VisualStyle::MinecraftVoxel: return "MinecraftVoxel";
    }
    return "RealisticLit";
}

renderer::VisualStyle StringToStyle(const std::string& s) {
    if (s == "AnimeCel") return renderer::VisualStyle::AnimeCel;
    if (s == "Cartoon3D") return renderer::VisualStyle::Cartoon3D;
    if (s == "MinecraftVoxel") return renderer::VisualStyle::MinecraftVoxel;
    return renderer::VisualStyle::RealisticLit;
}

renderer::VisualStyle InferStyleFromPrompt(const std::string& prompt) {
    const std::string lower = ToLower(prompt);
    if (lower.find("minecraft") != std::string::npos || lower.find("voxel") != std::string::npos ||
        lower.find("block") != std::string::npos) {
        return renderer::VisualStyle::MinecraftVoxel;
    }
    if (lower.find("anime") != std::string::npos || lower.find("cel") != std::string::npos) {
        return renderer::VisualStyle::AnimeCel;
    }
    if (lower.find("cartoon") != std::string::npos || lower.find("comedy") != std::string::npos) {
        return renderer::VisualStyle::Cartoon3D;
    }
    return renderer::VisualStyle::RealisticLit;
}

}  // namespace

StoryPlan StoryGenerator::GeneratePlanFromPrompt(const std::string& prompt) {
    StoryPlan plan{};
    plan.title = prompt.empty() ? "Untitled Story" : prompt.substr(0, 48);
    plan.prompt = prompt;
    plan.primaryStyle = InferStyleFromPrompt(prompt);

    plan.beats = {
        {"Setup", "Establish environment and hero character: " + plan.title, 4.0f, plan.primaryStyle, "WideEstablishing"},
        {"IncitingIncident", "Discover objective or threat", 3.5f, plan.primaryStyle, "MediumTracking"},
        {"Escalation", "Navigate obstacles and rising tension", 5.0f, plan.primaryStyle, "Orbit"},
        {"Climax", "Decisive confrontation or key action moment", 4.5f, plan.primaryStyle, "CloseUp"},
        {"Resolution", "Aftermath and closing shot", 3.0f, plan.primaryStyle, "WideEstablishing"}
    };
    return plan;
}

std::string StoryGenerator::SerializePlanToJson(const StoryPlan& plan) {
    json root;
    root["schemaVersion"] = plan.schemaVersion;
    root["title"] = plan.title;
    root["prompt"] = plan.prompt;
    root["primaryStyle"] = StyleToString(plan.primaryStyle);

    json beatsJson = json::array();
    for (const auto& beat : plan.beats) {
        beatsJson.push_back({
            {"beatType", beat.beatType},
            {"description", beat.description},
            {"durationSeconds", beat.durationSeconds},
            {"style", StyleToString(beat.style)},
            {"cameraShot", beat.cameraShot}
        });
    }
    root["beats"] = std::move(beatsJson);
    return root.dump(2);
}

bool StoryGenerator::DeserializePlanFromJson(std::string_view jsonText, StoryPlan& outPlan) {
    try {
        const json root = json::parse(jsonText.begin(), jsonText.end());
        if (!root.is_object()) {
            return false;
        }
        outPlan = {};
        outPlan.schemaVersion = root.value("schemaVersion", 1);
        outPlan.title = root.value("title", std::string("Untitled"));
        outPlan.prompt = root.value("prompt", std::string(""));
        outPlan.primaryStyle = StringToStyle(root.value("primaryStyle", std::string("RealisticLit")));

        if (root.contains("beats") && root["beats"].is_array()) {
            for (const auto& b : root["beats"]) {
                StoryBeat beat{};
                beat.beatType = b.value("beatType", std::string("Setup"));
                beat.description = b.value("description", std::string(""));
                beat.durationSeconds = b.value("durationSeconds", 4.0f);
                beat.style = StringToStyle(b.value("style", std::string("RealisticLit")));
                beat.cameraShot = b.value("cameraShot", std::string("WideEstablishing"));
                outPlan.beats.push_back(std::move(beat));
            }
        }
        return true;
    } catch (const std::exception& e) {
        core::LogError("AI", std::string("Failed to parse Story JSON: ") + e.what());
        return false;
    }
}

void StoryGenerator::BuildEditableProjectFromPlan(
    const StoryPlan& plan,
    scene::Scene& outScene,
    video::Timeline& outTimeline,
    animation::AnimationClip& outAnimClip
) {
    outScene.Clear();
    outAnimClip.Clear();
    outAnimClip.SetName(plan.title);

    // 1. Populate editable scene environment + articulated hero rig from style & prompt
    const scene::ObjectId groundId = outScene.CreateObject("GeneratedGround");
    if (auto* ground = outScene.FindObject(groundId)) {
        ground->transform.SetPosition(math::Vec3(0.0f, -0.05f, 0.0f));
        ground->render.meshType = scene::PrimitiveMeshType::Plane;
        ground->render.useCheckerTexture = (plan.primaryStyle == renderer::VisualStyle::MinecraftVoxel);
        ground->render.useVertexColor = false;
    }

    procedural::EnvironmentPreset envPreset = procedural::EnvironmentPreset::SurvivalCamp;
    std::string lowerPrompt = plan.prompt;
    std::transform(lowerPrompt.begin(), lowerPrompt.end(), lowerPrompt.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    switch (plan.primaryStyle) {
        case renderer::VisualStyle::MinecraftVoxel:
            envPreset = procedural::EnvironmentPreset::SurvivalCamp;
            break;
        case renderer::VisualStyle::RealisticLit:
            envPreset = (lowerPrompt.find("zombie") != std::string::npos ||
                         lowerPrompt.find("apocalypse") != std::string::npos)
                ? procedural::EnvironmentPreset::ZombieApocalypseStreet
                : procedural::EnvironmentPreset::AbandonedCity;
            break;
        case renderer::VisualStyle::AnimeCel:
            envPreset = (lowerPrompt.find("shrine") != std::string::npos ||
                         lowerPrompt.find("sakura") != std::string::npos ||
                         lowerPrompt.find("blossom") != std::string::npos)
                ? procedural::EnvironmentPreset::CherryBlossomShrine
                : procedural::EnvironmentPreset::DesertOutpost;
            break;
        case renderer::VisualStyle::Cartoon3D:
            envPreset = procedural::EnvironmentPreset::ForestBiome;
            break;
    }

    const auto worldRes = procedural::WorldGenerator::GenerateEnvironmentPreset(
        outScene, nullptr, envPreset, 1337u);
    const scene::ObjectId heroId = worldRes.heroRig.rootId;
    outScene.SetSelectedObject(heroId);
    outScene.GetActiveCamera().SetPosition(math::Vec3(0.0f, 2.2f, 7.0f));
    outScene.GetActiveCamera().LookAt(math::Vec3(0.0f, 1.0f, 0.0f));
    outScene.UpdateWorldTransforms();

    // 2. Populate editable Timeline tracks & clips + keyframed AnimationTracks
    outTimeline = video::Timeline{};
    outTimeline.SetFps(30.0f);
    const video::TrackId sceneTrack = outTimeline.AddTrack("Story Shots", video::TrackType::Scene);
    const video::TrackId animTrackId = outTimeline.AddTrack("Hero Action", video::TrackType::Animation);
    const video::TrackId audioTrackId = outTimeline.AddTrack("Narration / SFX", video::TrackType::Audio);

    for (const auto& limbTrack : worldRes.heroClip.GetTracks()) {
        outAnimClip.GetTracks().push_back(limbTrack);
    }

    auto& heroAnimTrack = outAnimClip.AddTrack(heroId, "StoryHeroRoot");
    float cursor = 0.0f;
    for (size_t i = 0; i < plan.beats.size(); ++i) {
        const auto& beat = plan.beats[i];
        outTimeline.AddClip(sceneTrack, beat.beatType + " (" + beat.cameraShot + ")", cursor, beat.durationSeconds);
        outTimeline.AddClip(animTrackId, "Action_" + beat.beatType, cursor, beat.durationSeconds);
        outTimeline.AddClip(audioTrackId, "Audio_" + beat.beatType, cursor, beat.durationSeconds);

        const float xOffset = static_cast<float>(i) * 0.8f - 1.5f;
        heroAnimTrack.positionChannel.SetKeyframe(
            cursor,
            math::Vec3(xOffset, 0.0f, 0.0f),
            animation::InterpolationMode::EaseInOut
        );
        cursor += beat.durationSeconds;
    }
}

}  // namespace frameflow::ai
