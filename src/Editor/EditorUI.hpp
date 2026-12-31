#pragma once

#include "Animation/AnimationController.hpp"
#include "Core/CommandHistory.hpp"
#include "Core/Math.hpp"
#include "Renderer/Renderer.hpp"
#include "Scene/CameraController.hpp"
#include "Scene/Scene.hpp"
#include "Video/Timeline.hpp"
#include "Video/VideoExporter.hpp"

#include <filesystem>
#include <string>

struct GLFWwindow;

namespace frameflow::editor {

struct ViewportFrameInfo {
    int width = 1280;
    int height = 720;
    bool hovered = false;
    bool focused = false;
    bool clickedForPick = false;
    float clickLocalX = 0.0f;
    float clickLocalY = 0.0f;
};

struct EditorState {
    bool isPlaying = true;
    bool showGizmos = true;
    bool showHierarchyPanel = true;
    bool showInspectorPanel = true;
    bool showAssetBrowserPanel = true;
    bool showTimelinePanel = true;
    bool showViewportPanel = true;
    bool showExportDialog = false;
    bool exportRequested = false;
    bool showRecoveryDialog = false;
    bool recoverSnapshotRequested = false;
    bool discardSnapshotRequested = false;
    bool forceAutosaveRequested = false;
    bool requestExit = false;
    bool resetLayoutRequested = false;

    renderer::RenderEnvironmentSettings envSettings{};
    int weatherPresetIndex = 0;  // 0=Clear, 1=Rain, 2=Storm, 3=Snow, 4=Ash
    float weatherIntensity = 0.85f;
    video::ExportSettings exportSettings;
    std::string sceneFilePath = "default_scene.ffscene.json";
    std::string statusMessage = "Ready";
    std::filesystem::path assetBrowserDir;
};

/**
 * @brief Dear ImGui studio editor interface (Viewport, Hierarchy, Inspector, Asset Browser, Timeline, Status Bar).
 */
class EditorUI {
public:
    EditorUI() = default;
    ~EditorUI();

    EditorUI(const EditorUI&) = delete;
    EditorUI& operator=(const EditorUI&) = delete;

    bool Initialize(GLFWwindow* window);
    void Shutdown();

    void BeginFrame();
    ViewportFrameInfo Draw(
        scene::Scene& scene,
        scene::CameraController& cameraController,
        animation::AnimationController* animController,
        video::Timeline* timeline,
        core::CommandHistory* history,
        unsigned int viewportTextureId,
        float deltaTime
    );
    void EndFrame();

    EditorState& GetState() { return state_; }
    const EditorState& GetState() const { return state_; }

    bool WantsMouseCapture() const;
    bool WantsKeyboardCapture() const;

private:
    void DrawMenuBar(
        scene::Scene& scene,
        scene::CameraController& cameraController,
        video::Timeline* timeline,
        core::CommandHistory* history
    );
    void DrawHierarchyPanel(scene::Scene& scene);
    void DrawHierarchyNode(scene::Scene& scene, scene::ObjectId id);
    void DrawInspectorPanel(scene::Scene& scene);
    void DrawAssetBrowserPanel(scene::Scene& scene);
    void DrawExportDialog();
    void DrawRecoveryDialog();
    void DrawTimelinePanel(video::Timeline& timeline, animation::AnimationController* animController, core::CommandHistory* history);
    void DrawStatusBar(const scene::Scene& scene, const video::Timeline* timeline, float deltaTime);
    ViewportFrameInfo DrawViewportPanel(
        animation::AnimationController* animController,
        unsigned int viewportTextureId,
        float deltaTime
    );

    EditorState state_;
    char hierarchyFilter_[128]{};
    char assetFilter_[128]{};
    bool initialized_ = false;
};

}  // namespace frameflow::editor
