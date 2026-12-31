#include "AI/StoryGenerator.hpp"
#include "Animation/AnimationController.hpp"
#include "Audio/AudioCueLibrary.hpp"
#include "Audio/AudioEnvelope.hpp"
#include "Audio/AudioMixer.hpp"
#include "Core/DependencyGraph.hpp"
#include "Procedural/DestructionEffects.hpp"
#include "Renderer/WeatherSystem.hpp"
#include "Scene/CinematicCameraRig.hpp"
#include "Scene/SceneSerializer.hpp"
#include "Video/FrameCache.hpp"

#include <cassert>
#include <filesystem>
#include <iostream>

int main() {
    using namespace frameflow;

    // 1. Minecraft Survival Story + Non-Destructive Editing + Audio Mixdown
    {
        const auto plan = ai::StoryGenerator::GeneratePlanFromPrompt(
            "Minecraft survival night around campfire");
        scene::Scene scene;
        video::Timeline timeline;
        animation::AnimationClip clip;
        ai::StoryGenerator::BuildEditableProjectFromPlan(plan, scene, timeline, clip);
        assert(scene.GetObjectCount() >= 10);

        // Non-destructive serialization round-trip preserves editable objects
        const std::string savedJson = scene::SceneSerializer::SerializeToJsonString(scene);
        scene::Scene restoredScene;
        assert(scene::SceneSerializer::DeserializeFromJsonString(savedJson, restoredScene));
        assert(restoredScene.GetObjectCount() == scene.GetObjectCount());

        // Selective Regeneration: audio-only change preserves visual frame cache
        core::DependencyGraph graph;
        graph.SetNodeRange(core::DependencyDomain::VisualObject, 1, 10ull, 0, 60);
        graph.SetNodeRange(core::DependencyDomain::AudioTrack, 1, 20ull, 0, 60);
        (void)graph.ConsumeDirtyVisualRanges();

        video::FrameCache cache(1024 * 1024);
        cache.Put(12, 8, 8, graph.ComputeVisualFrameHash(12), std::vector<uint8_t>(256, 7));

        graph.MarkChanged(core::DependencyDomain::AudioTrack, 1, 21ull);
        assert(graph.ConsumeDirtyVisualRanges().empty());
        assert(cache.Get(12, graph.ComputeVisualFrameHash(12)) != nullptr);

        // Synthesize SFX + Ducking + Mixdown WAV
        const auto sfxPath = std::filesystem::temp_directory_path() / "ff_prod_sfx.wav";
        const auto mixPath = std::filesystem::temp_directory_path() / "ff_prod_mix.wav";
        assert(audio::AudioCueLibrary::ExportSfxWav(audio::SfxPreset::Footstep, sfxPath.string(), 48000));

        audio::AudioMixClip musicClip;
        musicClip.wavFilePath = sfxPath.string();
        musicClip.gain = 0.9f;
        musicClip.gainEnvelope = audio::AudioEnvelope::BuildDialogueDucking({{0.05, 0.12}}, 1.0f, 0.25f, 0.02);
        assert(audio::AudioMixer::MixToStereoWav({musicClip}, 0.25, 48000, mixPath.string()));

        std::error_code ec;
        std::filesystem::remove(sfxPath, ec);
        std::filesystem::remove(mixPath, ec);
    }

    // 2. Realistic Cinematic Story: Zombie Apocalypse + Storm + Camera Rig + Debris
    {
        const auto plan = ai::StoryGenerator::GeneratePlanFromPrompt(
            "Realistic zombie apocalypse street survival");
        scene::Scene scene;
        video::Timeline timeline;
        animation::AnimationClip clip;
        ai::StoryGenerator::BuildEditableProjectFromPlan(plan, scene, timeline, clip);
        assert(scene.FindObjectByName("RoadBarricadeA") != nullptr);

        scene::CinematicCameraRig camRig;
        scene::CameraRigConfig cfg;
        cfg.mode = scene::CameraRigMode::Dolly;
        cfg.startPos = {0.0f, 2.5f, 9.0f};
        cfg.endPos = {0.0f, 1.8f, 3.5f};
        camRig.SetConfig(cfg);
        camRig.TriggerShake(0.6f);
        camRig.Evaluate(1.0f, 0.1f, scene.GetActiveCamera());

        renderer::WeatherSystem weather(256);
        weather.SetWeather(renderer::WeatherType::Storm, 1.0f);
        weather.Update(0.25f, scene.GetActiveCamera().GetPosition());
        assert(weather.GetActiveParticleCount() > 0);

        procedural::FractureDebrisSystem debris;
        debris.TriggerFracture(scene, {.impactOrigin = {0.0f, 1.0f, 0.0f}, .pieceCount = 6});
        debris.Update(scene, 0.1f);
        assert(debris.GetPieces().size() == 6);
    }

    std::cout << "[PASS] StoryProductionTests passed." << std::endl;
    return 0;
}
