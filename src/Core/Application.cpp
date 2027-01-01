#include "Animation/AnimationController.hpp"
#include "Audio/AudioMixer.hpp"
#include "Core/Application.hpp"
#include "Core/AutosaveManager.hpp"
#include "Core/CommandHistory.hpp"
#include "Core/Logger.hpp"
#include "Core/Math.hpp"
#include "Editor/EditorUI.hpp"
#include "Renderer/Framebuffer.hpp"
#include "Renderer/WeatherSystem.hpp"
#include "Scene/CameraController.hpp"
#include "Scene/Scene.hpp"
#include "Scene/SceneSerializer.hpp"
#include "Scene/TransformGizmo.hpp"
#include "Video/Timeline.hpp"
#include "Video/VideoExporter.hpp"

#include <nlohmann/json.hpp>

#include <cmath>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace frameflow::core {

namespace {

const renderer::Mesh* ResolveMesh(const renderer::Renderer& renderer, scene::PrimitiveMeshType type) {
    switch (type) {
        case scene::PrimitiveMeshType::Cube:
            return &renderer.GetCubeMesh();
        case scene::PrimitiveMeshType::Sphere:
            return &renderer.GetSphereMesh();
        case scene::PrimitiveMeshType::Plane:
            return &renderer.GetPlaneMesh();
        case scene::PrimitiveMeshType::Quad:
            return &renderer.GetQuadMesh();
        case scene::PrimitiveMeshType::None:
            return nullptr;
    }
    return nullptr;
}

void RenderShadowNode(
    const scene::Scene& scene,
    scene::ObjectId id,
    const renderer::Renderer& renderer,
    const math::Mat4& lightSpaceMatrix
) {
    const scene::SceneObject* obj = scene.FindObject(id);
    if (obj == nullptr || !obj->enabled) {
        return;
    }

    if (obj->render.visible && obj->render.meshType != scene::PrimitiveMeshType::Plane) {
        if (const renderer::Mesh* mesh = ResolveMesh(renderer, obj->render.meshType)) {
            renderer.DrawShadowCaster(*mesh, obj->transform.GetWorldMatrix(), lightSpaceMatrix);
        }
    }

    for (scene::ObjectId childId : obj->childrenIds) {
        RenderShadowNode(scene, childId, renderer, lightSpaceMatrix);
    }
}

void RenderSceneNode(
    const scene::Scene& scene,
    scene::ObjectId id,
    const renderer::Renderer& renderer,
    const math::Mat4& view,
    const math::Mat4& projection,
    const math::Mat4& lightSpaceMatrix,
    const renderer::RenderEnvironmentSettings& env
) {
    const scene::SceneObject* obj = scene.FindObject(id);
    if (obj == nullptr || !obj->enabled) {
        return;
    }

    if (obj->render.visible) {
        if (const renderer::Mesh* mesh = ResolveMesh(renderer, obj->render.meshType)) {
            renderer::Material mat{};
            mat.shader = &renderer.GetLitShader();
            mat.diffuseTexture = obj->render.useCheckerTexture
                                     ? &renderer.GetCheckerTexture()
                                     : &renderer.GetWhiteTexture();
            mat.baseColor = obj->render.baseColor;
            mat.shadowTint = obj->render.shadowTint;
            mat.specularStrength = obj->render.specularStrength;
            mat.shininess = obj->render.shininess;
            mat.metallic = obj->render.metallic;
            mat.roughness = obj->render.roughness;
            mat.rimStrength = obj->render.rimStrength;
            mat.celSpecThreshold = obj->render.celSpecThreshold;
            mat.useVertexColor = obj->render.useVertexColor;

            const auto& sDir = scene.GetDirectionalLight();
            renderer::DirectionalLight dirLight{
                sDir.direction, sDir.color, sDir.intensity, sDir.ambientStrength};

            const auto& sPoint = scene.GetPointLight();
            renderer::PointLight pointLight{
                sPoint.position, sPoint.color, sPoint.intensity,
                sPoint.constant, sPoint.linear, sPoint.quadratic};

            renderer.DrawMesh(
                *mesh,
                mat,
                obj->transform.GetWorldMatrix(),
                view,
                projection,
                scene.GetActiveCamera().GetPosition(),
                dirLight,
                pointLight,
                &lightSpaceMatrix,
                &env
            );

            if (env.style == renderer::VisualStyle::AnimeCel &&
                obj->render.meshType != scene::PrimitiveMeshType::Plane) {
                renderer.DrawOutline(*mesh, obj->transform.GetWorldMatrix(), view, projection, 0.025f);
            }
        }
    }

    for (scene::ObjectId childId : obj->childrenIds) {
        RenderSceneNode(scene, childId, renderer, view, projection, lightSpaceMatrix, env);
    }
}

}  // namespace

Application::Application(ApplicationConfig config)
    : config_(std::move(config)) {}

Application::~Application() {
    Shutdown();
}

int Application::Run() {
    if (!Initialize()) {
        return 1;
    }

    renderer::Framebuffer hdrSceneFbo;
    renderer::Framebuffer viewportLdrFbo;
    if (!hdrSceneFbo.Create(window_.GetWidth(), window_.GetHeight(), true) ||
        !viewportLdrFbo.Create(window_.GetWidth(), window_.GetHeight(), false)) {
        core::LogError("Core", "Failed to create HDR/LDR viewport framebuffers.");
        hdrSceneFbo.Shutdown();
        viewportLdrFbo.Shutdown();
        Shutdown();
        return 1;
    }

    editor::EditorUI editor;
    if (!editor.Initialize(window_.GetNativeHandle())) {
        core::LogError("Core", "Failed to initialize EditorUI.");
        hdrSceneFbo.Shutdown();
        viewportLdrFbo.Shutdown();
        Shutdown();
        return 1;
    }

    scene::Scene scene;
    scene.GetActiveCamera().SetPerspective(45.0f, renderer_.GetViewportAspect(), 0.1f, 100.0f);

    scene::CameraController cameraController;
    cameraController.SetOrbitTarget(math::Vec3(0.0f));
    cameraController.ResetCamera(scene.GetActiveCamera());

    const scene::ObjectId floorId = scene.CreateObject("FloorPlane");
    if (auto* floor = scene.FindObject(floorId)) {
        floor->transform.SetPosition(math::Vec3(0.0f, -1.1f, 0.0f));
        floor->render.meshType = scene::PrimitiveMeshType::Plane;
        floor->render.baseColor = math::Vec3(0.75f, 0.78f, 0.82f);
        floor->render.specularStrength = 0.25f;
        floor->render.shininess = 16.0f;
        floor->render.useVertexColor = false;
        floor->render.useCheckerTexture = true;
    }

    const scene::ObjectId heroCubeId = scene.CreateObject("HeroCube");
    if (auto* hero = scene.FindObject(heroCubeId)) {
        hero->render.meshType = scene::PrimitiveMeshType::Cube;
        hero->render.specularStrength = 0.65f;
        hero->render.shininess = 48.0f;
        hero->render.useVertexColor = true;
    }
    scene.SetSelectedObject(heroCubeId);

    const scene::ObjectId childOrbitId = scene.CreateObject("OrbitingChildCube", heroCubeId);
    if (auto* child = scene.FindObject(childOrbitId)) {
        child->transform.SetPosition(math::Vec3(-2.1f, 0.0f, 0.0f));
        child->transform.SetScale(math::Vec3(0.55f));
        child->render.meshType = scene::PrimitiveMeshType::Cube;
        child->render.specularStrength = 0.65f;
        child->render.shininess = 48.0f;
        child->render.useVertexColor = true;
    }

    const scene::ObjectId sphereId = scene.CreateObject("GlossySphere");
    if (auto* sphere = scene.FindObject(sphereId)) {
        sphere->transform.SetPosition(math::Vec3(2.1f, 0.0f, -0.5f));
        sphere->render.meshType = scene::PrimitiveMeshType::Sphere;
        sphere->render.baseColor = math::Vec3(0.92f, 0.52f, 0.32f);
        sphere->render.specularStrength = 0.90f;
        sphere->render.shininess = 64.0f;
        sphere->render.useVertexColor = false;
    }

    // Keyframed animation clip for GlossySphere (Track 6 Animation Preview)
    animation::AnimationClip demoClip("DemoBounce");
    {
        auto& sphereTrack = demoClip.AddTrack(sphereId, "GlossySphere");
        sphereTrack.positionChannel.SetKeyframe(0.0f, math::Vec3(2.1f, -0.3f, -0.5f), animation::InterpolationMode::EaseInOut);
        sphereTrack.positionChannel.SetKeyframe(1.5f, math::Vec3(2.1f, 0.9f, -0.5f), animation::InterpolationMode::EaseInOut);
        sphereTrack.positionChannel.SetKeyframe(3.0f, math::Vec3(2.1f, -0.3f, -0.5f), animation::InterpolationMode::EaseInOut);
        sphereTrack.scaleChannel.SetKeyframe(0.0f, math::Vec3(1.0f), animation::InterpolationMode::EaseInOut);
        sphereTrack.scaleChannel.SetKeyframe(1.5f, math::Vec3(1.25f), animation::InterpolationMode::EaseInOut);
        sphereTrack.scaleChannel.SetKeyframe(3.0f, math::Vec3(1.0f), animation::InterpolationMode::EaseInOut);
    }

    animation::AnimationController animController;
    animController.SetClip(&demoClip);
    animController.SetLooping(true);
    animController.Play();

    core::CommandHistory commandHistory;
    video::Timeline timeline;
    timeline.SetFps(30.0f);
    const video::TrackId sceneTrackId = timeline.AddTrack("Scene / Camera", video::TrackType::Scene);
    const video::TrackId animTrackId = timeline.AddTrack("Sphere Bounce", video::TrackType::Animation);
    const video::TrackId audioTrackId = timeline.AddTrack("Audio Bed", video::TrackType::Audio);
    const video::ClipId mainShotId = timeline.AddClip(sceneTrackId, "MainShot_01", 0.0f, 6.0f);
    timeline.AddClip(animTrackId, "DemoBounce", 0.0f, 3.0f);
    timeline.AddClip(audioTrackId, "AmbientTrack", 0.0f, 6.0f);
    timeline.SetSelectedClip(mainShotId);

    renderer::RenderEnvironmentSettings envSettings{};
    renderer::WeatherSystem weatherSystem(2048);
    weatherSystem.CreateGpuResources();
    int lastWeatherIndex = -1;
    float lastWeatherIntensity = -1.0f;
    core::AutosaveManager autosave(std::filesystem::current_path() / ".frameflow_recovery", 30.0);
    if (autosave.HasRecoverySnapshot()) {
        editor.GetState().showRecoveryDialog = true;
    }
    double autosaveCheckElapsed = 0.0;
    double lastTime = window_.GetTimeSeconds();
    float simElapsed = 0.0f;
    editor::ViewportFrameInfo lastViewportInfo{};

    if (config_.exportShowcaseAndExit) {
        scene::Scene showcaseScene;
        showcaseScene.GetActiveCamera().SetPerspective(45.0f, 16.0f / 9.0f, 0.1f, 100.0f);
        showcaseScene.GetDirectionalLight().direction = math::Vec3(-0.45f, -1.0f, -0.35f);
        showcaseScene.GetDirectionalLight().color = math::Vec3(1.0f, 0.94f, 0.86f);
        showcaseScene.GetDirectionalLight().intensity = 1.20f;
        showcaseScene.GetDirectionalLight().ambientStrength = 0.22f;
        showcaseScene.GetPointLight().color = math::Vec3(0.32f, 0.65f, 1.0f);
        showcaseScene.GetPointLight().intensity = 2.10f;

        const scene::ObjectId sFloorId = showcaseScene.CreateObject("FloorPlane");
        if (auto* fl = showcaseScene.FindObject(sFloorId)) {
            fl->transform.SetPosition(math::Vec3(0.0f, -1.1f, 0.0f));
            fl->transform.SetScale(math::Vec3(8.0f, 1.0f, 8.0f));
            fl->render.meshType = scene::PrimitiveMeshType::Plane;
            fl->render.baseColor = math::Vec3(0.76f, 0.80f, 0.86f);
            fl->render.specularStrength = 0.35f;
            fl->render.shininess = 24.0f;
            fl->render.useVertexColor = false;
            fl->render.useCheckerTexture = true;
        }

        const scene::ObjectId sHeroId = showcaseScene.CreateObject("HeroCube");
        if (auto* h = showcaseScene.FindObject(sHeroId)) {
            h->render.meshType = scene::PrimitiveMeshType::Cube;
            h->render.specularStrength = 0.72f;
            h->render.shininess = 56.0f;
            h->render.metallic = 0.15f;
            h->render.roughness = 0.32f;
            h->render.useVertexColor = true;
        }

        const scene::ObjectId sMiniId = showcaseScene.CreateObject("OrbitingChildCube");
        if (auto* m = showcaseScene.FindObject(sMiniId)) {
            m->transform.SetScale(math::Vec3(0.55f));
            m->render.meshType = scene::PrimitiveMeshType::Cube;
            m->render.specularStrength = 0.75f;
            m->render.shininess = 64.0f;
            m->render.metallic = 0.20f;
            m->render.roughness = 0.28f;
            m->render.useVertexColor = true;
        }

        const scene::ObjectId sSphereId = showcaseScene.CreateObject("GlossySphere");
        if (auto* sp = showcaseScene.FindObject(sSphereId)) {
            sp->transform.SetPosition(math::Vec3(2.1f, 0.2f, -0.4f));
            sp->render.meshType = scene::PrimitiveMeshType::Sphere;
            sp->render.baseColor = math::Vec3(0.98f, 0.56f, 0.18f);
            sp->render.specularStrength = 0.95f;
            sp->render.shininess = 96.0f;
            sp->render.metallic = 0.32f;
            sp->render.roughness = 0.18f;
            sp->render.useVertexColor = false;
        }

        // Keyframed 15-second animation clip (Scene 1: 0-4s, Scene 2: 4-10s, Scene 3: 10-15s)
        animation::AnimationClip showcaseClip("FRAMEFLOW_TEST_001_Master");
        {
            using animation::InterpolationMode;
            auto& heroTr = showcaseClip.AddTrack(sHeroId, "HeroCube");
            heroTr.positionChannel.SetKeyframe(0.0f, math::Vec3(0.0f, -0.35f, 0.0f), InterpolationMode::EaseInOut);
            heroTr.positionChannel.SetKeyframe(4.0f, math::Vec3(0.0f, 0.05f, 0.0f), InterpolationMode::EaseInOut);
            heroTr.positionChannel.SetKeyframe(10.0f, math::Vec3(-0.1f, 0.15f, 0.0f), InterpolationMode::EaseInOut);
            heroTr.positionChannel.SetKeyframe(15.0f, math::Vec3(0.0f, 0.0f, 0.0f), InterpolationMode::EaseInOut);
            heroTr.rotationChannel.SetKeyframe(0.0f, math::QuatFromEulerRadians(math::Vec3(0.0f)), InterpolationMode::EaseInOut);
            heroTr.rotationChannel.SetKeyframe(4.0f, math::QuatFromEulerRadians(math::Vec3(math::Radians(15.0f), math::Radians(65.0f), math::Radians(6.0f))), InterpolationMode::EaseInOut);
            heroTr.rotationChannel.SetKeyframe(7.0f, math::QuatFromEulerRadians(math::Vec3(math::Radians(28.0f), math::Radians(160.0f), math::Radians(14.0f))), InterpolationMode::EaseInOut);
            heroTr.rotationChannel.SetKeyframe(10.0f, math::QuatFromEulerRadians(math::Vec3(math::Radians(32.0f), math::Radians(250.0f), math::Radians(10.0f))), InterpolationMode::EaseInOut);
            heroTr.rotationChannel.SetKeyframe(15.0f, math::QuatFromEulerRadians(math::Vec3(math::Radians(18.0f), math::Radians(340.0f), 0.0f)), InterpolationMode::EaseInOut);

            auto& miniTr = showcaseClip.AddTrack(sMiniId, "OrbitingChildCube");
            miniTr.positionChannel.SetKeyframe(0.0f, math::Vec3(-2.4f, 0.4f, 0.4f), InterpolationMode::EaseInOut);
            miniTr.positionChannel.SetKeyframe(4.0f, math::Vec3(-2.1f, 0.55f, 0.6f), InterpolationMode::EaseInOut);
            miniTr.positionChannel.SetKeyframe(6.0f, math::Vec3(0.0f, 0.95f, -2.2f), InterpolationMode::EaseInOut);
            miniTr.positionChannel.SetKeyframe(8.0f, math::Vec3(2.2f, 0.85f, 1.1f), InterpolationMode::EaseInOut);
            miniTr.positionChannel.SetKeyframe(10.0f, math::Vec3(-1.4f, 0.65f, 1.7f), InterpolationMode::EaseInOut);
            miniTr.positionChannel.SetKeyframe(15.0f, math::Vec3(-1.95f, 0.45f, 0.35f), InterpolationMode::EaseInOut);
            miniTr.rotationChannel.SetKeyframe(0.0f, math::QuatFromEulerRadians(math::Vec3(0.0f)), InterpolationMode::Linear);
            miniTr.rotationChannel.SetKeyframe(7.5f, math::QuatFromEulerRadians(math::Vec3(math::Radians(120.0f), math::Radians(180.0f), 0.0f)), InterpolationMode::Linear);
            miniTr.rotationChannel.SetKeyframe(15.0f, math::QuatFromEulerRadians(math::Vec3(math::Radians(240.0f), math::Radians(360.0f), 0.0f)), InterpolationMode::Linear);

            auto& sphereTr = showcaseClip.AddTrack(sSphereId, "GlossySphere");
            sphereTr.positionChannel.SetKeyframe(0.0f, math::Vec3(3.8f, -0.55f, -2.4f), InterpolationMode::EaseInOut);
            sphereTr.positionChannel.SetKeyframe(4.0f, math::Vec3(2.1f, 0.35f, -0.5f), InterpolationMode::EaseInOut);
            sphereTr.positionChannel.SetKeyframe(7.0f, math::Vec3(1.9f, 0.85f, -0.2f), InterpolationMode::EaseInOut);
            sphereTr.positionChannel.SetKeyframe(10.0f, math::Vec3(2.2f, 0.25f, -0.6f), InterpolationMode::EaseInOut);
            sphereTr.positionChannel.SetKeyframe(15.0f, math::Vec3(1.85f, 0.20f, -0.35f), InterpolationMode::EaseInOut);
            sphereTr.scaleChannel.SetKeyframe(0.0f, math::Vec3(0.65f), InterpolationMode::EaseInOut);
            sphereTr.scaleChannel.SetKeyframe(4.0f, math::Vec3(1.0f), InterpolationMode::EaseInOut);
            sphereTr.scaleChannel.SetKeyframe(10.0f, math::Vec3(1.08f), InterpolationMode::EaseInOut);
            sphereTr.scaleChannel.SetKeyframe(15.0f, math::Vec3(1.0f), InterpolationMode::EaseInOut);
        }

        animation::AnimationChannel<math::Vec3> camPosChannel;
        animation::AnimationChannel<math::Vec3> camTargetChannel;
        {
            using animation::InterpolationMode;
            camPosChannel.SetKeyframe(0.0f, math::Vec3(-4.6f, 2.7f, 7.2f), InterpolationMode::EaseInOut);
            camPosChannel.SetKeyframe(4.0f, math::Vec3(-2.4f, 2.2f, 6.2f), InterpolationMode::EaseInOut);
            camPosChannel.SetKeyframe(7.0f, math::Vec3(2.8f, 2.5f, 5.6f), InterpolationMode::EaseInOut);
            camPosChannel.SetKeyframe(10.0f, math::Vec3(3.8f, 1.9f, 4.6f), InterpolationMode::EaseInOut);
            camPosChannel.SetKeyframe(15.0f, math::Vec3(0.75f, 1.35f, 4.35f), InterpolationMode::EaseInOut);

            camTargetChannel.SetKeyframe(0.0f, math::Vec3(0.2f, -0.1f, -0.2f), InterpolationMode::EaseInOut);
            camTargetChannel.SetKeyframe(4.0f, math::Vec3(0.35f, 0.1f, -0.1f), InterpolationMode::EaseInOut);
            camTargetChannel.SetKeyframe(10.0f, math::Vec3(0.45f, 0.15f, -0.15f), InterpolationMode::EaseInOut);
            camTargetChannel.SetKeyframe(15.0f, math::Vec3(0.25f, 0.10f, -0.15f), InterpolationMode::EaseInOut);
        }

        video::Timeline showcaseTimeline;
        showcaseTimeline.SetFps(30.0f);
        const auto trScene = showcaseTimeline.AddTrack("Scene Environment", video::TrackType::Scene);
        const auto trHero = showcaseTimeline.AddTrack("Main Cube", video::TrackType::Animation);
        const auto trMini = showcaseTimeline.AddTrack("Secondary Cube", video::TrackType::Animation);
        const auto trSphere = showcaseTimeline.AddTrack("Glossy Sphere", video::TrackType::Animation);
        const auto trCam = showcaseTimeline.AddTrack("Camera", video::TrackType::Scene);
        const auto trAudio = showcaseTimeline.AddTrack("Ambient Music", video::TrackType::Audio);
        showcaseTimeline.AddClip(trScene, "StudioStage_15s", 0.0f, 15.0f);
        showcaseTimeline.AddClip(trHero, "HeroCube_Keyframes", 0.0f, 15.0f);
        showcaseTimeline.AddClip(trMini, "OrbitCube_Keyframes", 0.0f, 15.0f);
        showcaseTimeline.AddClip(trSphere, "GlossySphere_Keyframes", 0.0f, 15.0f);
        showcaseTimeline.AddClip(trCam, "CinematicCamera_15s", 0.0f, 15.0f);
        const auto audioClipId = showcaseTimeline.AddClip(trAudio, "AmbientCinematicPad", 0.0f, 15.0f);

        const std::filesystem::path mp4Path(config_.showcaseOutputMp4);
        const std::filesystem::path projectDir(config_.showcaseProjectDir);
        std::error_code dirEc;
        std::filesystem::create_directories(mp4Path.parent_path(), dirEc);
        std::filesystem::create_directories(projectDir, dirEc);

        const std::filesystem::path wavPath = projectDir / "ambient_pad.wav";
        {
            constexpr int sampleRate = 48000;
            constexpr int durationSec = 15;
            constexpr size_t totalFramesAudio = static_cast<size_t>(sampleRate) * durationSec;
            std::vector<int16_t> stereoSamples(totalFramesAudio * 2, 0);
            constexpr double twoPi = 6.283185307179586;
            for (size_t i = 0; i < totalFramesAudio; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(sampleRate);
                const double fadeIn = std::min(1.0, t / 2.0);
                const double fadeOut = std::min(1.0, (static_cast<double>(durationSec) - t) / 2.5);
                const double env = fadeIn * fadeOut * 0.12;
                const double padL = std::sin(twoPi * 130.81 * t) * 0.45 +
                                    std::sin(twoPi * 196.00 * t) * 0.30 +
                                    std::sin(twoPi * 293.66 * t) * 0.25;
                const double padR = std::sin(twoPi * 130.81 * t) * 0.45 +
                                    std::sin(twoPi * 196.50 * t) * 0.30 +
                                    std::sin(twoPi * 329.63 * t) * 0.25;
                stereoSamples[i * 2] = static_cast<int16_t>(std::clamp(padL * env, -1.0, 1.0) * 32767.0);
                stereoSamples[i * 2 + 1] = static_cast<int16_t>(std::clamp(padR * env, -1.0, 1.0) * 32767.0);
            }
            audio::AudioMixer::WriteStereoWavPcm16(wavPath.string(), sampleRate, stereoSamples);
        }
        if (auto* ac = showcaseTimeline.FindClip(audioClipId)) {
            ac->assetRef = wavPath.string();
        }

        // Save editable project files
        scene::SceneSerializer::SaveToFile(showcaseScene, (projectDir / "scene.ffscene.json").string());
        {
            nlohmann::json proj;
            proj["projectName"] = "FRAMEFLOW_TEST_001";
            proj["videoTitle"] = "The Beginning - FRAMEFLOW Cinematic Showcase";
            proj["durationSeconds"] = 15.0;
            proj["resolution"] = {1920, 1080};
            proj["fps"] = 30;
            proj["sceneFile"] = "scene.ffscene.json";
            proj["audioFile"] = "ambient_pad.wav";
            proj["timelineTracks"] = nlohmann::json::array();
            for (const auto& track : showcaseTimeline.GetTracks()) {
                nlohmann::json tj;
                tj["id"] = track.id;
                tj["name"] = track.name;
                tj["clips"] = nlohmann::json::array();
                for (const auto& clip : track.clips) {
                    tj["clips"].push_back({
                        {"id", clip.id},
                        {"name", clip.name},
                        {"startTime", clip.startTime},
                        {"duration", clip.duration},
                        {"assetRef", clip.assetRef}
                    });
                }
                proj["timelineTracks"].push_back(tj);
            }
            std::ofstream ofs(projectDir / "project.ffproj.json");
            if (ofs.is_open()) {
                ofs << proj.dump(2);
            }
        }

        renderer::RenderEnvironmentSettings showcaseEnv{};
        showcaseEnv.style = renderer::VisualStyle::RealisticLit;
        showcaseEnv.fogColor = math::Vec3(0.06f, 0.08f, 0.13f);
        showcaseEnv.fogDensity = 0.015f;
        showcaseEnv.fogHeightFalloff = 0.28f;
        showcaseEnv.bloomEnabled = true;
        showcaseEnv.bloomIntensity = 0.30f;
        showcaseEnv.godRaysEnabled = true;
        showcaseEnv.godRayIntensity = 0.14f;

        video::ExportSettings expSettings;
        expSettings.resolutionPreset = video::ResolutionPreset::FHD_1080p;
        expSettings.fpsPreset = video::FpsPreset::FPS_30;
        expSettings.durationSeconds = 15.0f;
        expSettings.crf = 18;
        expSettings.outputPath = mp4Path.string();
        expSettings.optionalAudioPath = wavPath.string();

        const auto dim = video::VideoExporter::ResolveDimensions(expSettings);
        animation::AnimationController showcaseAnim;
        showcaseAnim.SetClip(&showcaseClip);
        showcaseAnim.SetLooping(false);

        renderer::Framebuffer exportHdrFbo;
        renderer::Framebuffer exportLdrFbo;
        bool exportOk = false;
        if (exportHdrFbo.Create(dim.width, dim.height, true) &&
            exportLdrFbo.Create(dim.width, dim.height, false)) {
            exportOk = video::VideoExporter::ExportToMp4(
                expSettings,
                [&](int /*frameIdx*/, float timeSec, std::vector<uint8_t>& outRgba) {
                    showcaseAnim.SetTime(timeSec);
                    showcaseAnim.Evaluate(showcaseScene);

                    const math::Vec3 camPos = camPosChannel.Evaluate(timeSec, math::Vec3(-4.6f, 2.7f, 7.2f));
                    const math::Vec3 camTarget = camTargetChannel.Evaluate(timeSec, math::Vec3(0.0f));
                    showcaseScene.GetActiveCamera().SetPosition(camPos);
                    showcaseScene.GetActiveCamera().LookAt(camTarget);

                    showcaseScene.GetPointLight().position = math::Vec3(
                        std::cos(timeSec * 0.65f) * 3.2f,
                        2.1f,
                        std::sin(timeSec * 0.65f) * 3.2f
                    );
                    showcaseScene.UpdateWorldTransforms();

                    const auto& sDir = showcaseScene.GetDirectionalLight();
                    const renderer::DirectionalLight dirLight{
                        sDir.direction, sDir.color, sDir.intensity, sDir.ambientStrength};
                    const math::Mat4 expLightSpace = renderer_.ComputeLightSpaceMatrix(dirLight);

                    renderer_.BeginShadowPass();
                    for (scene::ObjectId rootId : showcaseScene.GetRootObjectIds()) {
                        RenderShadowNode(showcaseScene, rootId, renderer_, expLightSpace);
                    }
                    renderer_.EndShadowPass();

                    exportHdrFbo.Bind();
                    renderer_.BeginFrame(showcaseEnv.fogColor.x, showcaseEnv.fogColor.y, showcaseEnv.fogColor.z, 1.0f);
                    const math::Mat4& expView = showcaseScene.GetActiveCamera().GetViewMatrix();
                    const math::Mat4& expProj = showcaseScene.GetActiveCamera().GetProjectionMatrix();
                    for (scene::ObjectId rootId : showcaseScene.GetRootObjectIds()) {
                        RenderSceneNode(showcaseScene, rootId, renderer_, expView, expProj, expLightSpace, showcaseEnv);
                    }
                    exportHdrFbo.Unbind();

                    renderer_.ApplyPostProcess(exportHdrFbo.GetColorAttachmentId(), exportLdrFbo, showcaseEnv);
                    return exportLdrFbo.ReadRgbaPixels(outRgba);
                }
            );
        }

        exportLdrFbo.Shutdown();
        exportHdrFbo.Shutdown();
        weatherSystem.DestroyGpuResources();
        editor.Shutdown();
        autosave.DiscardRecoverySnapshot();
        {
            std::error_code ec;
            std::filesystem::remove(std::filesystem::current_path() / ".frameflow_recovery", ec);
        }
        viewportLdrFbo.Shutdown();
        hdrSceneFbo.Shutdown();
        Shutdown();
        return exportOk ? 0 : 1;
    }

    while (!window_.ShouldClose() && !editor.GetState().requestExit) {
        const double currentTime = window_.GetTimeSeconds();
        const float deltaTime = static_cast<float>(currentTime - lastTime);
        lastTime = currentTime;

        window_.PollEvents(0.0);
        const platform::InputState input = window_.PollInputState();

        if (lastViewportInfo.hovered || lastViewportInfo.focused) {
            cameraController.Update(scene.GetActiveCamera(), input, deltaTime);
        }

        if (editor.GetState().isPlaying) {
            simElapsed += deltaTime;
            if (auto* hero = scene.FindObject(heroCubeId)) {
                hero->transform.SetRotationDegrees(math::Vec3(simElapsed * 32.0f, simElapsed * 52.0f, 0.0f));
            }
            scene.GetPointLight().position = math::Vec3(
                std::cos(simElapsed * 0.8f) * 3.0f,
                2.1f,
                std::sin(simElapsed * 0.8f) * 3.0f
            );
            animController.Update(scene, deltaTime);
            const float nextPlayhead = timeline.GetPlayheadTime() + deltaTime;
            timeline.SetPlayheadTime(nextPlayhead > 6.0f ? 0.0f : nextPlayhead);
        } else {
            animController.Evaluate(scene);
        }

        scene.UpdateWorldTransforms();
        envSettings = editor.GetState().envSettings;
        if (lastWeatherIndex != editor.GetState().weatherPresetIndex ||
            std::fabs(lastWeatherIntensity - editor.GetState().weatherIntensity) > 0.01f) {
            lastWeatherIndex = editor.GetState().weatherPresetIndex;
            lastWeatherIntensity = editor.GetState().weatherIntensity;
            weatherSystem.SetWeather(
                static_cast<renderer::WeatherType>(lastWeatherIndex),
                lastWeatherIntensity
            );
        }
        weatherSystem.Update(deltaTime, scene.GetActiveCamera().GetPosition());
        float weatherSunScale = 1.0f;
        float weatherLightningBoost = 0.0f;
        weatherSystem.ApplyToEnvironment(envSettings, weatherSunScale, weatherLightningBoost);

        if (lastViewportInfo.width > 0 && lastViewportInfo.height > 0) {
            hdrSceneFbo.Resize(lastViewportInfo.width, lastViewportInfo.height);
            viewportLdrFbo.Resize(lastViewportInfo.width, lastViewportInfo.height);
            scene.GetActiveCamera().SetAspectRatio(
                static_cast<float>(viewportLdrFbo.GetWidth()) / static_cast<float>(viewportLdrFbo.GetHeight())
            );
        }

        // Pass 1: Directional Shadow Map
        const auto& sDir = scene.GetDirectionalLight();
        const renderer::DirectionalLight dirLight{
            sDir.direction, sDir.color, sDir.intensity, sDir.ambientStrength};
        const math::Mat4 lightSpaceMatrix = renderer_.ComputeLightSpaceMatrix(dirLight);

        renderer_.BeginShadowPass();
        for (scene::ObjectId rootId : scene.GetRootObjectIds()) {
            RenderShadowNode(scene, rootId, renderer_, lightSpaceMatrix);
        }
        renderer_.EndShadowPass();

        // Pass 2: HDR Geometry + Shadows + Fog
        hdrSceneFbo.Bind();
        renderer_.BeginFrame(envSettings.fogColor.x, envSettings.fogColor.y, envSettings.fogColor.z, 1.0f);
        const math::Mat4& view = scene.GetActiveCamera().GetViewMatrix();
        const math::Mat4& projection = scene.GetActiveCamera().GetProjectionMatrix();
        for (scene::ObjectId rootId : scene.GetRootObjectIds()) {
            RenderSceneNode(scene, rootId, renderer_, view, projection, lightSpaceMatrix, envSettings);
        }
        weatherSystem.Draw(projection * view);
        if (editor.GetState().showGizmos) {
            if (const auto* selected = scene.FindObject(scene.GetSelectedObject())) {
                const math::Vec3 selectedWorldPos(selected->transform.GetWorldMatrix()[3]);
                renderer_.DrawGizmoAxes(selectedWorldPos, view, projection, 1.15f);
            }
        }
        hdrSceneFbo.Unbind();

        // Pass 3: ACES Tone Mapping & Post-Process -> LDR Viewport FBO
        renderer_.ApplyPostProcess(hdrSceneFbo.GetColorAttachmentId(), viewportLdrFbo, envSettings);

        // Pass 4: Dear ImGui Editor UI
        renderer_.SetViewport(window_.GetWidth(), window_.GetHeight());
        renderer_.BeginFrame(0.05f, 0.05f, 0.06f, 1.0f);

        editor.BeginFrame();
        lastViewportInfo = editor.Draw(
            scene,
            cameraController,
            &animController,
            &timeline,
            &commandHistory,
            viewportLdrFbo.GetColorAttachmentId(),
            deltaTime
        );
        editor.EndFrame();

        if (lastViewportInfo.clickedForPick) {
            const scene::Ray pickRay = scene.ScreenPointToRay(
                lastViewportInfo.clickLocalX,
                lastViewportInfo.clickLocalY,
                static_cast<float>(lastViewportInfo.width),
                static_cast<float>(lastViewportInfo.height)
            );
            scene::GizmoAxis hitAxis = scene::GizmoAxis::None;
            if (editor.GetState().showGizmos) {
                if (const auto* sel = scene.FindObject(scene.GetSelectedObject())) {
                    const math::Vec3 selWorldPos(sel->transform.GetWorldMatrix()[3]);
                    hitAxis = scene::TransformGizmo::HitTestAxis(pickRay, selWorldPos, 1.15f, 0.16f);
                }
            }
            if (hitAxis != scene::GizmoAxis::None) {
                if (auto* sel = scene.FindObject(scene.GetSelectedObject())) {
                    const math::Vec3 dir = scene::TransformGizmo::AxisDirection(hitAxis);
                    if (editor.GetState().activeTool == editor::BlenderToolMode::Rotate) {
                        sel->transform.SetRotationDegrees(sel->transform.GetRotationDegrees() + dir * 15.0f);
                    } else if (editor.GetState().activeTool == editor::BlenderToolMode::Scale) {
                        sel->transform.SetScale(sel->transform.GetScale() + dir * 0.1f);
                    } else {
                        sel->transform.SetPosition(sel->transform.GetPosition() + dir * 0.25f);
                    }
                    editor.GetState().statusMessage = "Gizmo adjusted selected object";
                }
            } else {
                const scene::ObjectId picked = scene.PickObject(pickRay);
                if (picked != scene::kInvalidObjectId) {
                    scene.SetSelectedObject(picked);
                }
            }
        }

        if (editor.GetState().recoverSnapshotRequested) {
            editor.GetState().recoverSnapshotRequested = false;
            if (const auto snap = autosave.LoadRecoverySnapshot()) {
                if (scene::SceneSerializer::DeserializeFromJsonString(*snap, scene)) {
                    editor.GetState().statusMessage = "Restored scene from recovery snapshot.";
                } else {
                    editor.GetState().statusMessage = "Failed to parse recovery snapshot.";
                }
            }
        }
        if (editor.GetState().discardSnapshotRequested) {
            editor.GetState().discardSnapshotRequested = false;
            autosave.DiscardRecoverySnapshot();
            editor.GetState().statusMessage = "Discarded recovery snapshot.";
        }
        if (editor.GetState().forceAutosaveRequested) {
            editor.GetState().forceAutosaveRequested = false;
            if (autosave.ForceSave(scene::SceneSerializer::SerializeToJsonString(scene))) {
                editor.GetState().statusMessage = "Saved recovery snapshot.";
            }
        } else {
            autosaveCheckElapsed += deltaTime;
            if (autosaveCheckElapsed >= 30.0) {
                autosaveCheckElapsed = 0.0;
                autosave.MarkDirty();
                autosave.Tick(30.0, scene::SceneSerializer::SerializeToJsonString(scene));
            }
        }

        if (editor.GetState().exportRequested) {
            editor.GetState().exportRequested = false;
            const auto exportSettings = editor.GetState().exportSettings;
            const auto dim = video::VideoExporter::ResolveDimensions(exportSettings);

            renderer::Framebuffer exportHdrFbo;
            renderer::Framebuffer exportLdrFbo;
            if (exportHdrFbo.Create(dim.width, dim.height, true) &&
                exportLdrFbo.Create(dim.width, dim.height, false)) {
                const float savedAspect = scene.GetActiveCamera().GetAspectRatio();
                scene.GetActiveCamera().SetAspectRatio(
                    static_cast<float>(dim.width) / static_cast<float>(dim.height)
                );

                const bool ok = video::VideoExporter::ExportToMp4(
                    exportSettings,
                    [&](int /*frameIdx*/, float timeSec, std::vector<uint8_t>& outRgba) {
                        animController.SetTime(timeSec);
                        animController.Evaluate(scene);
                        if (auto* hero = scene.FindObject(heroCubeId)) {
                            hero->transform.SetRotationDegrees(math::Vec3(timeSec * 32.0f, timeSec * 52.0f, 0.0f));
                        }
                        scene.GetPointLight().position = math::Vec3(
                            std::cos(timeSec * 0.8f) * 3.0f,
                            2.1f,
                            std::sin(timeSec * 0.8f) * 3.0f
                        );
                        scene.UpdateWorldTransforms();
                        envSettings = editor.GetState().envSettings;

                        const math::Mat4 expLightSpace = renderer_.ComputeLightSpaceMatrix(dirLight);
                        renderer_.BeginShadowPass();
                        for (scene::ObjectId rootId : scene.GetRootObjectIds()) {
                            RenderShadowNode(scene, rootId, renderer_, expLightSpace);
                        }
                        renderer_.EndShadowPass();

                        exportHdrFbo.Bind();
                        renderer_.BeginFrame(envSettings.fogColor.x, envSettings.fogColor.y, envSettings.fogColor.z, 1.0f);
                        const math::Mat4& expView = scene.GetActiveCamera().GetViewMatrix();
                        const math::Mat4& expProj = scene.GetActiveCamera().GetProjectionMatrix();
                        for (scene::ObjectId rootId : scene.GetRootObjectIds()) {
                            RenderSceneNode(scene, rootId, renderer_, expView, expProj, expLightSpace, envSettings);
                        }
                        exportHdrFbo.Unbind();

                        renderer_.ApplyPostProcess(exportHdrFbo.GetColorAttachmentId(), exportLdrFbo, envSettings);
                        return exportLdrFbo.ReadRgbaPixels(outRgba);
                    }
                );

                scene.GetActiveCamera().SetAspectRatio(savedAspect);
                editor.GetState().statusMessage = ok
                    ? ("Exported " + exportSettings.outputPath)
                    : "MP4 export failed";
            } else {
                editor.GetState().statusMessage = "Failed to allocate export FBOs";
            }

            exportLdrFbo.Shutdown();
            exportHdrFbo.Shutdown();
        }

        window_.SwapBuffers();
    }

    // Strict RAII shutdown ordering
    weatherSystem.DestroyGpuResources();
    editor.Shutdown();
    autosave.DiscardRecoverySnapshot();
    {
        std::error_code ec;
        std::filesystem::remove(std::filesystem::current_path() / ".frameflow_recovery", ec);
    }

    viewportLdrFbo.Shutdown();
    hdrSceneFbo.Shutdown();
    Shutdown();
    return 0;
}

bool Application::Initialize() {
    if (initialized_) {
        return true;
    }

    platform::WindowConfig windowConfig;
    windowConfig.title = config_.title;
    windowConfig.width = config_.windowWidth;
    windowConfig.height = config_.windowHeight;

    if (!window_.Initialize(windowConfig)) {
        core::LogError("Core", "Application window initialization failed.");
        return false;
    }

    window_.SetResizeCallback([this](int width, int height) {
        renderer_.SetViewport(width, height);
    });

    if (!renderer_.Initialize(window_.GetWidth(), window_.GetHeight())) {
        core::LogError("Core", "Application renderer initialization failed.");
        window_.Shutdown();
        return false;
    }

    initialized_ = true;
    core::LogInfo(
        "Core",
        "FRAMEFLOW initialized (" + std::to_string(window_.GetWidth()) + "x" +
            std::to_string(window_.GetHeight()) + ")."
    );
    return true;
}

void Application::Shutdown() {
    if (!initialized_) {
        return;
    }

    renderer_.Shutdown();
    window_.Shutdown();
    initialized_ = false;
    core::LogInfo("Core", "FRAMEFLOW shut down cleanly.");
}

}  // namespace frameflow::core
