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

enum class BlenderWorkspace {
    Layout = 0,
    Animation,
    Shading,
    Rendering
};

enum class BlenderToolMode {
    Select = 0,
    Move,
    Rotate,
    Scale
};

enum class PropertiesTab {
    Object = 0,
    Material,
    World,
    Render
};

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
    bool showHierarchyPanel = true;   // Blender Outliner
    bool showInspectorPanel = true;   // Blender Properties
    bool showAssetBrowserPanel = false;
    bool showAiAssistantPanel = false;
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

    BlenderWorkspace workspace = BlenderWorkspace::Layout;
    BlenderToolMode activeTool = BlenderToolMode::Select;
    PropertiesTab propertiesTab = PropertiesTab::Object;

    float mainSplitRatio = 0.75f;      // Left (Viewport+Timeline) vs Right (Outliner+Properties)
    float timelineSplitRatio = 0.76f;  // Top (3D Viewport) vs Bottom (Timeline)
    float outlinerSplitRatio = 0.38f;  // Top (Outliner) vs Bottom (Properties)

    renderer::RenderEnvironmentSettings envSettings{};
    int weatherPresetIndex = 0;  // 0=Clear, 1=Rain, 2=Storm, 3=Snow, 4=Ash
    float weatherIntensity = 0.85f;
    video::ExportSettings exportSettings;
    std::string sceneFilePath = "default_scene.ffscene.json";
    std::string statusMessage = "Ready";
    std::filesystem::path assetBrowserDir;
};

/**
 * @brief Blender-inspired Dear ImGui studio interface (3D Viewport + T-Shelf,
 *        Outliner, Tabbed Properties, Timeline, Asset Browser, and Status Bar).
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
    void DrawOutlinerPanel(scene::Scene& scene);
    void DrawOutlinerNode(scene::Scene& scene, scene::ObjectId id);
    void DrawPropertiesPanel(scene::Scene& scene);
    void DrawAssetBrowserPanel(scene::Scene& scene);
    void DrawAiAssistantPanel(scene::Scene& scene, video::Timeline* timeline);
    void DrawExportDialog();
    void DrawRecoveryDialog();
    void DrawTimelinePanel(video::Timeline& timeline, animation::AnimationController* animController, core::CommandHistory* history);
    void DrawStatusBar(const scene::Scene& scene, const video::Timeline* timeline, float deltaTime);
    ViewportFrameInfo DrawViewportPanel(
        scene::Scene& scene,
        animation::AnimationController* animController,
        unsigned int viewportTextureId,
        float deltaTime
    );

    EditorState state_;
    char hierarchyFilter_[128]{};
    char assetFilter_[128]{};
    char aiPrompt_[512] = "Minecraft survival night around campfire";
    bool initialized_ = false;
};

}  // namespace frameflow::editor
