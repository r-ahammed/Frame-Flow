#include "Editor/EditorUI.hpp"
#include "AI/StoryGenerator.hpp"
#include "Core/Logger.hpp"
#include "Procedural/CartoonCharacter.hpp"
#include "Procedural/WorldGenerator.hpp"
#include "Scene/SceneSerializer.hpp"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>

namespace frameflow::editor {

namespace {

const char* MeshTypeLabel(scene::PrimitiveMeshType type) {
    switch (type) {
        case scene::PrimitiveMeshType::None: return "Empty";
        case scene::PrimitiveMeshType::Cube: return "Mesh (Cube)";
        case scene::PrimitiveMeshType::Sphere: return "Mesh (Sphere)";
        case scene::PrimitiveMeshType::Plane: return "Mesh (Plane)";
        case scene::PrimitiveMeshType::Quad: return "Mesh (Quad)";
    }
    return "Empty";
}

constexpr ImGuiWindowFlags kDockedPaneFlags =
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

void DrawConnectedSplitter(
    const char* id,
    bool vertical,
    const ImVec2& pos,
    const ImVec2& size,
    float& ratio,
    float totalSpan,
    float minFirstPx,
    float minSecondPx
) {
    if (totalSpan <= minFirstPx + minSecondPx + 1.0f) {
        return;
    }

    ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(size, ImGuiCond_Always);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    constexpr ImGuiWindowFlags splitterFlags =
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing;

    if (ImGui::Begin(id, nullptr, splitterFlags)) {
        ImGui::SetCursorPos(ImVec2(0.0f, 0.0f));
        ImGui::InvisibleButton("##Drag", size);
        const bool hovered = ImGui::IsItemHovered();
        const bool active = ImGui::IsItemActive();

        if (hovered || active) {
            ImGui::SetMouseCursor(vertical ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_ResizeNS);
            ImDrawList* fg = ImGui::GetForegroundDrawList();
            if (vertical) {
                const float cx = pos.x + size.x * 0.5f;
                fg->AddLine(ImVec2(cx, pos.y), ImVec2(cx, pos.y + size.y), IM_COL32(71, 114, 179, 235), 2.0f);
            } else {
                const float cy = pos.y + size.y * 0.5f;
                fg->AddLine(ImVec2(pos.x, cy), ImVec2(pos.x + size.x, cy), IM_COL32(71, 114, 179, 235), 2.0f);
            }
        }

        if (active && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0.0f)) {
            const float delta = vertical ? ImGui::GetIO().MouseDelta.x : ImGui::GetIO().MouseDelta.y;
            float firstPx = std::clamp(ratio * totalSpan + delta, minFirstPx, totalSpan - minSecondPx);
            ratio = firstPx / totalSpan;
        }
    }
    ImGui::End();
    ImGui::PopStyleVar(3);
}

const char* OutlinerIcon(scene::PrimitiveMeshType type) {
    switch (type) {
        case scene::PrimitiveMeshType::None: return "[E]";
        case scene::PrimitiveMeshType::Cube: return "[M]";
        case scene::PrimitiveMeshType::Sphere: return "[S]";
        case scene::PrimitiveMeshType::Plane: return "[P]";
        case scene::PrimitiveMeshType::Quad: return "[Q]";
    }
    return "[O]";
}

const char* VisualStyleLabel(renderer::VisualStyle style) {
    switch (style) {
        case renderer::VisualStyle::RealisticLit: return "Rendered";
        case renderer::VisualStyle::AnimeCel: return "Cel";
        case renderer::VisualStyle::Cartoon3D: return "Cartoon";
        case renderer::VisualStyle::MinecraftVoxel: return "Voxel";
    }
    return "Rendered";
}

bool ContainsCaseInsensitive(const std::string& text, const char* query) {
    if (query == nullptr || query[0] == '\0') {
        return true;
    }
    std::string lowerText;
    lowerText.reserve(text.size());
    for (unsigned char c : text) {
        lowerText.push_back(static_cast<char>(std::tolower(c)));
    }
    std::string lowerQuery;
    for (const char* p = query; *p != '\0'; ++p) {
        lowerQuery.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(*p))));
    }
    return lowerText.find(lowerQuery) != std::string::npos;
}

void ApplyBlenderTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 2.0f;
    style.ChildRounding = 3.0f;
    style.FrameRounding = 3.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding = 3.0f;
    style.TabRounding = 3.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(7.0f, 7.0f);
    style.FramePadding = ImVec2(6.0f, 3.0f);
    style.ItemSpacing = ImVec2(6.0f, 4.0f);
    style.IndentSpacing = 14.0f;
    style.ScrollbarSize = 11.0f;

    // Blender 4.x neutral charcoal + Blender Blue (#4772B3) + Active Orange (#E87D0D)
    ImVec4* c = style.Colors;
    c[ImGuiCol_Text]                 = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.54f, 0.54f, 0.54f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.18f, 0.18f, 0.18f, 1.00f);  // #2E2E2E
    c[ImGuiCol_ChildBg]              = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);  // #262626
    c[ImGuiCol_PopupBg]              = ImVec4(0.13f, 0.13f, 0.13f, 0.98f);
    c[ImGuiCol_Border]               = ImVec4(0.09f, 0.09f, 0.09f, 1.00f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.24f, 0.24f, 0.24f, 1.00f);
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.28f, 0.45f, 0.70f, 1.00f);  // Blender Blue
    c[ImGuiCol_TitleBg]              = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);
    c[ImGuiCol_MenuBarBg]            = ImVec4(0.11f, 0.11f, 0.11f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.28f, 0.45f, 0.70f, 0.65f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.32f, 0.50f, 0.78f, 0.85f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.91f, 0.49f, 0.05f, 0.85f);  // Blender Orange
    c[ImGuiCol_Button]               = ImVec4(0.27f, 0.27f, 0.27f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.34f, 0.34f, 0.34f, 1.00f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.28f, 0.45f, 0.70f, 1.00f);
    c[ImGuiCol_SliderGrab]           = ImVec4(0.45f, 0.45f, 0.45f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(0.91f, 0.49f, 0.05f, 1.00f);
    c[ImGuiCol_CheckMark]            = ImVec4(0.91f, 0.49f, 0.05f, 1.00f);
    c[ImGuiCol_Tab]                  = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
    c[ImGuiCol_TabHovered]           = ImVec4(0.28f, 0.45f, 0.70f, 0.90f);
    c[ImGuiCol_TabSelected]          = ImVec4(0.28f, 0.45f, 0.70f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.11f, 0.11f, 0.11f, 1.00f);
}

}  // namespace

EditorUI::~EditorUI() {
    Shutdown();
}

bool EditorUI::Initialize(GLFWwindow* window) {
    if (initialized_) {
        return true;
    }
    if (window == nullptr) {
        core::LogError("Editor", "EditorUI::Initialize called with null GLFWwindow.");
        return false;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ApplyBlenderTheme();

    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        core::LogError("Editor", "ImGui_ImplGlfw_InitForOpenGL failed.");
        ImGui::DestroyContext();
        return false;
    }

    if (!ImGui_ImplOpenGL3_Init("#version 450")) {
        core::LogError("Editor", "ImGui_ImplOpenGL3_Init failed.");
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        return false;
    }

    state_.assetBrowserDir = std::filesystem::current_path();
    initialized_ = true;
    core::LogInfo("Editor", "Blender-style Dear ImGui studio initialized.");
    return true;
}

void EditorUI::Shutdown() {
    if (!initialized_) {
        return;
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    initialized_ = false;
}

void EditorUI::BeginFrame() {
    if (!initialized_) {
        return;
    }
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

ViewportFrameInfo EditorUI::Draw(
    scene::Scene& scene,
    scene::CameraController& cameraController,
    animation::AnimationController* animController,
    video::Timeline* timeline,
    core::CommandHistory* history,
    unsigned int viewportTextureId,
    float deltaTime
) {
    ViewportFrameInfo viewportInfo{};
    if (!initialized_) {
        return viewportInfo;
    }

    if (ImGui::BeginMainMenuBar()) {
        DrawMenuBar(scene, cameraController, timeline, history);
        ImGui::EndMainMenuBar();
    }

    const ImGuiViewport* mainViewport = ImGui::GetMainViewport();
    const ImVec2 workPos = mainViewport->WorkPos;
    constexpr float statusBarHeight = 24.0f;
    const ImVec2 workSize(mainViewport->WorkSize.x, std::max(120.0f, mainViewport->WorkSize.y - statusBarHeight));

    if (state_.resetLayoutRequested) {
        state_.mainSplitRatio = 0.75f;
        state_.outlinerSplitRatio = 0.38f;
        state_.timelineSplitRatio = (state_.workspace == BlenderWorkspace::Animation) ? 0.64f : 0.76f;
    }

    const bool hasTimeline = state_.showTimelinePanel && (timeline != nullptr);
    const bool hasLeft = state_.showViewportPanel || hasTimeline;
    const bool hasRight = state_.showHierarchyPanel || state_.showInspectorPanel;

    constexpr float kMinLeftW = 260.0f;
    constexpr float kMinRightW = 220.0f;
    constexpr float kMinPaneH = 110.0f;
    constexpr float kSplitterThickness = 6.0f;

    float mainW = workSize.x;
    float rightW = 0.0f;
    if (hasLeft && hasRight) {
        mainW = std::clamp(workSize.x * state_.mainSplitRatio, kMinLeftW, std::max(kMinLeftW, workSize.x - kMinRightW));
        rightW = std::max(kMinRightW, workSize.x - mainW);
        state_.mainSplitRatio = mainW / workSize.x;
    } else if (hasRight) {
        mainW = 0.0f;
        rightW = workSize.x;
    }

    float viewportH = workSize.y;
    float timelineH = 0.0f;
    if (state_.showViewportPanel && hasTimeline) {
        viewportH = std::clamp(workSize.y * state_.timelineSplitRatio, kMinPaneH, std::max(kMinPaneH, workSize.y - kMinPaneH));
        timelineH = std::max(kMinPaneH, workSize.y - viewportH);
        state_.timelineSplitRatio = viewportH / workSize.y;
    } else if (hasTimeline) {
        viewportH = 0.0f;
        timelineH = workSize.y;
    }

    float outlinerH = workSize.y;
    float propertiesH = 0.0f;
    if (state_.showHierarchyPanel && state_.showInspectorPanel) {
        outlinerH = std::clamp(workSize.y * state_.outlinerSplitRatio, kMinPaneH, std::max(kMinPaneH, workSize.y - kMinPaneH));
        propertiesH = std::max(kMinPaneH, workSize.y - outlinerH);
        state_.outlinerSplitRatio = outlinerH / workSize.y;
    } else if (state_.showInspectorPanel) {
        outlinerH = 0.0f;
        propertiesH = workSize.y;
    }

    if (state_.showViewportPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x, workPos.y), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(mainW, viewportH), ImGuiCond_Always);
        viewportInfo = DrawViewportPanel(scene, animController, viewportTextureId, deltaTime);
    }

    if (hasTimeline) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x, workPos.y + viewportH), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(mainW, timelineH), ImGuiCond_Always);
        DrawTimelinePanel(*timeline, animController, history);
    }

    if (state_.showHierarchyPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + mainW, workPos.y), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(rightW, outlinerH), ImGuiCond_Always);
        DrawOutlinerPanel(scene);
    }

    if (state_.showInspectorPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + mainW, workPos.y + outlinerH), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(rightW, propertiesH), ImGuiCond_Always);
        DrawPropertiesPanel(scene);
    }

    // Connected Blender-style seam splitters: dragging any edge shrinks one pane and grows its neighbor.
    if (hasLeft && hasRight) {
        DrawConnectedSplitter(
            "##MainVertSplitter", true,
            ImVec2(workPos.x + mainW - kSplitterThickness * 0.5f, workPos.y),
            ImVec2(kSplitterThickness, workSize.y),
            state_.mainSplitRatio, workSize.x, kMinLeftW, kMinRightW);
    }
    if (state_.showViewportPanel && hasTimeline) {
        DrawConnectedSplitter(
            "##TimelineHorizSplitter", false,
            ImVec2(workPos.x, workPos.y + viewportH - kSplitterThickness * 0.5f),
            ImVec2(mainW, kSplitterThickness),
            state_.timelineSplitRatio, workSize.y, kMinPaneH, kMinPaneH);
    }
    if (state_.showHierarchyPanel && state_.showInspectorPanel) {
        DrawConnectedSplitter(
            "##OutlinerHorizSplitter", false,
            ImVec2(workPos.x + mainW, workPos.y + outlinerH - kSplitterThickness * 0.5f),
            ImVec2(rightW, kSplitterThickness),
            state_.outlinerSplitRatio, workSize.y, kMinPaneH, kMinPaneH);
    }

    if (state_.showAssetBrowserPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + 48.0f, workPos.y + 48.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(320.0f, 380.0f), ImGuiCond_FirstUseEver);
        DrawAssetBrowserPanel(scene);
    }

    if (state_.showAiAssistantPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + 64.0f, workPos.y + 64.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(380.0f, 260.0f), ImGuiCond_FirstUseEver);
        DrawAiAssistantPanel(scene, timeline);
    }

    if (state_.showExportDialog) {
        DrawExportDialog();
    }

    if (state_.showRecoveryDialog) {
        DrawRecoveryDialog();
    }

    DrawStatusBar(scene, timeline, deltaTime);
    state_.resetLayoutRequested = false;
    return viewportInfo;
}

void EditorUI::EndFrame() {
    if (!initialized_) {
        return;
    }
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool EditorUI::WantsMouseCapture() const {
    return initialized_ && ImGui::GetIO().WantCaptureMouse;
}

bool EditorUI::WantsKeyboardCapture() const {
    return initialized_ && ImGui::GetIO().WantCaptureKeyboard;
}

void EditorUI::DrawMenuBar(
    scene::Scene& scene,
    scene::CameraController& cameraController,
    video::Timeline* timeline,
    core::CommandHistory* history
) {
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New Empty Scene")) {
            scene.Clear();
            state_.statusMessage = "Cleared scene.";
        }
        if (ImGui::BeginMenu("New From Template")) {
            auto loadPreset = [&](procedural::EnvironmentPreset preset, const char* label, renderer::VisualStyle style) {
                scene.Clear();
                if (timeline != nullptr) {
                    timeline->GetTracks().clear();
                    timeline->SetPlayheadTime(0.0f);
                    timeline->SetSelectedClip(0);
                }
                const auto floorId = scene.CreateObject("Ground");
                if (auto* floor = scene.FindObject(floorId)) {
                    floor->transform.SetPosition({0.0f, -0.05f, 0.0f});
                    floor->render.meshType = scene::PrimitiveMeshType::Plane;
                    floor->render.baseColor = {0.36f, 0.48f, 0.34f};
                    floor->render.useVertexColor = false;
                    floor->render.useCheckerTexture = true;
                }
                const auto res = procedural::WorldGenerator::GenerateEnvironmentPreset(scene, timeline, preset, 1337u);
                scene.SetSelectedObject(res.heroRig.rootId);
                state_.envSettings.style = style;
                state_.statusMessage = std::string("Loaded template: ") + label;
            };
            if (ImGui::MenuItem("Minecraft Survival Camp")) {
                loadPreset(procedural::EnvironmentPreset::SurvivalCamp, "Survival Camp", renderer::VisualStyle::MinecraftVoxel);
            }
            if (ImGui::MenuItem("Forest Biome")) {
                loadPreset(procedural::EnvironmentPreset::ForestBiome, "Forest Biome", renderer::VisualStyle::Cartoon3D);
            }
            if (ImGui::MenuItem("Abandoned City")) {
                loadPreset(procedural::EnvironmentPreset::AbandonedCity, "Abandoned City", renderer::VisualStyle::RealisticLit);
            }
            if (ImGui::MenuItem("Desert Outpost")) {
                loadPreset(procedural::EnvironmentPreset::DesertOutpost, "Desert Outpost", renderer::VisualStyle::AnimeCel);
            }
            if (ImGui::MenuItem("Cherry Blossom Shrine (Anime)")) {
                loadPreset(procedural::EnvironmentPreset::CherryBlossomShrine, "Cherry Blossom Shrine", renderer::VisualStyle::AnimeCel);
            }
            if (ImGui::MenuItem("Zombie Apocalypse Street")) {
                loadPreset(procedural::EnvironmentPreset::ZombieApocalypseStreet, "Zombie Apocalypse Street", renderer::VisualStyle::RealisticLit);
            }
            ImGui::EndMenu();
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Save Scene", "Ctrl+S")) {
            if (scene::SceneSerializer::SaveToFile(scene, state_.sceneFilePath)) {
                state_.statusMessage = "Saved scene to " + state_.sceneFilePath;
            } else {
                state_.statusMessage = "Failed to save scene.";
            }
        }
        if (ImGui::MenuItem("Load Scene")) {
            if (scene::SceneSerializer::LoadFromFile(state_.sceneFilePath, scene)) {
                state_.statusMessage = "Loaded scene from " + state_.sceneFilePath;
            } else {
                state_.statusMessage = "Failed to load " + state_.sceneFilePath;
            }
        }
        if (ImGui::MenuItem("Save Recovery Snapshot")) {
            state_.forceAutosaveRequested = true;
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Quit")) {
            state_.requestExit = true;
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {
        const bool canUndo = (history != nullptr && history->CanUndo());
        const bool canRedo = (history != nullptr && history->CanRedo());
        if (ImGui::MenuItem("Undo", "Ctrl+Z", false, canUndo)) {
            history->Undo();
            state_.statusMessage = "Undo";
        }
        if (ImGui::MenuItem("Redo", "Ctrl+Y", false, canRedo)) {
            history->Redo();
            state_.statusMessage = "Redo";
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Add")) {
        auto spawnPrimitive = [&](const char* name, scene::PrimitiveMeshType type) {
            const scene::ObjectId id = scene.CreateObject(name);
            if (auto* obj = scene.FindObject(id)) {
                obj->render.meshType = type;
                obj->render.useVertexColor = (type == scene::PrimitiveMeshType::Cube);
            }
            scene.SetSelectedObject(id);
            state_.statusMessage = std::string("Added ") + name;
        };

        if (ImGui::MenuItem("Cube")) spawnPrimitive("Cube", scene::PrimitiveMeshType::Cube);
        if (ImGui::MenuItem("UV Sphere")) spawnPrimitive("Sphere", scene::PrimitiveMeshType::Sphere);
        if (ImGui::MenuItem("Plane")) spawnPrimitive("Plane", scene::PrimitiveMeshType::Plane);
        if (ImGui::MenuItem("Quad")) spawnPrimitive("Quad", scene::PrimitiveMeshType::Quad);
        if (ImGui::MenuItem("Empty")) spawnPrimitive("Empty", scene::PrimitiveMeshType::None);
        ImGui::Separator();
        if (ImGui::MenuItem("Block Character Rig")) {
            const auto rig = procedural::BlockCharacterBuilder::SpawnIntoScene(scene);
            scene.SetSelectedObject(rig.rootId);
            state_.statusMessage = "Added Block Character Rig";
        }
        if (ImGui::MenuItem("Cartoon Character Rig")) {
            const auto rig = procedural::CartoonCharacterBuilder::SpawnIntoScene(scene);
            scene.SetSelectedObject(rig.rootId);
            state_.statusMessage = "Added Cartoon Character Rig";
        }
        if (ImGui::MenuItem("Voxel Block (Grid)")) {
            const auto id = scene.CreateObject("VoxelBlock");
            if (auto* blk = scene.FindObject(id)) {
                blk->transform.SetPosition(scene.GetActiveCamera().GetPosition() +
                                           scene.GetActiveCamera().GetForward() * 3.0f);
                blk->render.meshType = scene::PrimitiveMeshType::Cube;
                blk->render.baseColor = {0.42f, 0.65f, 0.32f};
                blk->render.useVertexColor = false;
            }
            scene.SetSelectedObject(id);
            state_.statusMessage = "Placed Voxel Block";
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Render")) {
        if (ImGui::MenuItem("Render Animation (MP4)...")) {
            state_.showExportDialog = true;
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("3D Viewport", nullptr, &state_.showViewportPanel);
        ImGui::MenuItem("Outliner", nullptr, &state_.showHierarchyPanel);
        ImGui::MenuItem("Properties", nullptr, &state_.showInspectorPanel);
        ImGui::MenuItem("Timeline", nullptr, &state_.showTimelinePanel);
        ImGui::MenuItem("Asset Browser", nullptr, &state_.showAssetBrowserPanel);
        ImGui::MenuItem("AI Assistant", nullptr, &state_.showAiAssistantPanel);
        ImGui::Separator();
        ImGui::MenuItem("Show Gizmos", nullptr, &state_.showGizmos);
        if (ImGui::MenuItem("Frame Reset (Home)")) {
            cameraController.ResetCamera(scene.GetActiveCamera());
            state_.statusMessage = "Camera reset";
        }
        if (ImGui::MenuItem("Reset Blender Layout")) {
            state_.resetLayoutRequested = true;
        }
        ImGui::EndMenu();
    }

    // Blender-style Workspace Tabs in the top header bar
    ImGui::Separator();
    auto workspaceBtn = [&](const char* label, BlenderWorkspace ws) {
        const bool active = (state_.workspace == ws);
        if (active) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.00f));
        }
        if (ImGui::SmallButton(label)) {
            state_.workspace = ws;
            state_.resetLayoutRequested = true;
            if (ws == BlenderWorkspace::Shading) {
                state_.propertiesTab = PropertiesTab::Material;
            } else if (ws == BlenderWorkspace::Rendering) {
                state_.propertiesTab = PropertiesTab::Render;
            } else if (ws == BlenderWorkspace::Layout) {
                state_.propertiesTab = PropertiesTab::Object;
            }
        }
        if (active) {
            ImGui::PopStyleColor();
        }
        ImGui::SameLine();
    };
    workspaceBtn("Layout", BlenderWorkspace::Layout);
    workspaceBtn("Animation", BlenderWorkspace::Animation);
    workspaceBtn("Shading", BlenderWorkspace::Shading);
    workspaceBtn("Rendering", BlenderWorkspace::Rendering);
    ImGui::Separator();
    if (ImGui::SmallButton("AI Assistant")) {
        state_.showAiAssistantPanel = !state_.showAiAssistantPanel;
    }
}

void EditorUI::DrawOutlinerPanel(scene::Scene& scene) {
    if (!ImGui::Begin("Outliner", &state_.showHierarchyPanel, kDockedPaneFlags)) {
        ImGui::End();
        return;
    }

    ImGui::SetNextItemWidth(-28.0f);
    ImGui::InputTextWithHint("##OutlinerSearch", "Search...", hierarchyFilter_, sizeof(hierarchyFilter_));
    ImGui::SameLine();
    if (ImGui::Button("X##ClearOutliner")) {
        hierarchyFilter_[0] = '\0';
    }

    if (ImGui::SmallButton("+ Cube")) {
        const scene::ObjectId id = scene.CreateObject("Cube");
        scene.FindObject(id)->render.meshType = scene::PrimitiveMeshType::Cube;
        scene.SetSelectedObject(id);
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Dup") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        const scene::ObjectId copyId = scene.DuplicateObject(scene.GetSelectedObject(), true);
        if (copyId != scene::kInvalidObjectId) scene.SetSelectedObject(copyId);
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Del") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        scene.DestroyObject(scene.GetSelectedObject());
    }
    ImGui::Separator();

    ImGui::BeginChild("##OutlinerScroll", ImVec2(0.0f, 0.0f), false);
    const std::vector<scene::ObjectId> roots = scene.GetRootObjectIds();
    for (scene::ObjectId rootId : roots) {
        DrawOutlinerNode(scene, rootId);
    }

    if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered()) {
        scene.SetSelectedObject(scene::kInvalidObjectId);
    }
    ImGui::EndChild();

    ImGui::End();
}

void EditorUI::DrawOutlinerNode(scene::Scene& scene, scene::ObjectId id) {
    scene::SceneObject* obj = scene.FindObject(id);
    if (obj == nullptr) {
        return;
    }

    const bool matchesSelf = ContainsCaseInsensitive(obj->name, hierarchyFilter_);
    const bool hasFilter = (hierarchyFilter_[0] != '\0');
    if (hasFilter && !matchesSelf && obj->childrenIds.empty()) {
        return;
    }

    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
    if (obj->childrenIds.empty()) {
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }
    if (hasFilter) {
        flags |= ImGuiTreeNodeFlags_DefaultOpen;
    }
    const bool selected = (scene.GetSelectedObject() == id);
    if (selected) {
        flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (selected) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.00f, 0.65f, 0.20f, 1.00f));  // Blender active orange
    } else if (!obj->enabled) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.48f, 0.48f, 0.48f, 1.00f));
    }

    const bool opened = ImGui::TreeNodeEx(
        reinterpret_cast<void*>(static_cast<uintptr_t>(id)),
        flags,
        "%s %s",
        OutlinerIcon(obj->render.meshType),
        obj->name.c_str()
    );

    if (selected || !obj->enabled) {
        ImGui::PopStyleColor();
    }

    if (ImGui::IsItemClicked()) {
        scene.SetSelectedObject(id);
    }

    if (opened && !obj->childrenIds.empty()) {
        const std::vector<scene::ObjectId> children = obj->childrenIds;
        for (scene::ObjectId childId : children) {
            DrawOutlinerNode(scene, childId);
        }
        ImGui::TreePop();
    }
}

void EditorUI::DrawPropertiesPanel(scene::Scene& scene) {
    if (!ImGui::Begin("Properties", &state_.showInspectorPanel, kDockedPaneFlags)) {
        ImGui::End();
        return;
    }

    // Blender-style Properties Tab Bar
    auto propTab = [&](const char* label, PropertiesTab tab) {
        const bool active = (state_.propertiesTab == tab);
        if (active) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.00f));
        if (ImGui::SmallButton(label)) state_.propertiesTab = tab;
        if (active) ImGui::PopStyleColor();
        ImGui::SameLine();
    };
    propTab("Object", PropertiesTab::Object);
    propTab("Material", PropertiesTab::Material);
    propTab("World", PropertiesTab::World);
    propTab("Render", PropertiesTab::Render);
    ImGui::NewLine();
    ImGui::Separator();

    scene::SceneObject* obj = scene.FindObject(scene.GetSelectedObject());

    if (state_.propertiesTab == PropertiesTab::Object) {
        if (obj != nullptr) {
            ImGui::TextColored(ImVec4(0.91f, 0.56f, 0.16f, 1.0f), "%s", obj->name.c_str());
            ImGui::SameLine();
            ImGui::TextDisabled("(#%llu)", static_cast<unsigned long long>(obj->id));
            ImGui::Checkbox("Visible in Viewport", &obj->enabled);

            char nameBuf[128]{};
            std::strncpy(nameBuf, obj->name.c_str(), sizeof(nameBuf) - 1);
            if (ImGui::InputText("Name", nameBuf, sizeof(nameBuf))) {
                obj->name = nameBuf;
            }

            if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
                math::Vec3 pos = obj->transform.GetPosition();
                math::Vec3 rot = obj->transform.GetRotationDegrees();
                math::Vec3 scl = obj->transform.GetScale();
                if (ImGui::DragFloat3("Location", &pos.x, 0.05f)) obj->transform.SetPosition(pos);
                if (ImGui::DragFloat3("Rotation", &rot.x, 0.5f)) obj->transform.SetRotationDegrees(rot);
                if (ImGui::DragFloat3("Scale", &scl.x, 0.05f, 0.01f, 100.0f)) obj->transform.SetScale(scl);
            }
        } else {
            ImGui::TextDisabled("Select an object in the 3D Viewport or Outliner.");
        }
    } else if (state_.propertiesTab == PropertiesTab::Material) {
        if (obj != nullptr) {
            ImGui::Checkbox("Render Visible", &obj->render.visible);
            const char* meshLabels[] = {"None", "Cube", "Sphere", "Plane", "Quad"};
            int meshIdx = static_cast<int>(obj->render.meshType);
            if (ImGui::Combo("Mesh Data", &meshIdx, meshLabels, 5)) {
                obj->render.meshType = static_cast<scene::PrimitiveMeshType>(meshIdx);
            }
            ImGui::ColorEdit3("Base Color", &obj->render.baseColor.x);
            ImGui::ColorEdit3("Anime Shadow Tint", &obj->render.shadowTint.x);
            ImGui::SliderFloat("Metallic", &obj->render.metallic, 0.0f, 1.0f);
            ImGui::SliderFloat("Roughness", &obj->render.roughness, 0.05f, 1.0f);
            ImGui::SliderFloat("Specular", &obj->render.specularStrength, 0.0f, 2.0f);
            ImGui::SliderFloat("Shininess", &obj->render.shininess, 2.0f, 128.0f);
            ImGui::SliderFloat("Anime Rim Light", &obj->render.rimStrength, 0.0f, 1.5f);
            ImGui::SliderFloat("Cel Spec Step", &obj->render.celSpecThreshold, 0.05f, 0.95f);
            ImGui::Checkbox("Vertex Colors", &obj->render.useVertexColor);
            ImGui::Checkbox("Checker Texture", &obj->render.useCheckerTexture);
            ImGui::TextDisabled("Type: %s", MeshTypeLabel(obj->render.meshType));
        } else {
            ImGui::TextDisabled("No active object selected for Material editing.");
        }
    } else if (state_.propertiesTab == PropertiesTab::World) {
        auto& dir = scene.GetDirectionalLight();
        if (ImGui::CollapsingHeader("Time of Day & Sun", ImGuiTreeNodeFlags_DefaultOpen)) {
            if (ImGui::SmallButton("Dawn")) {
                dir.direction = {-0.6f, -0.35f, -0.5f};
                dir.color = {1.0f, 0.78f, 0.58f};
                dir.intensity = 0.85f;
                dir.ambientStrength = 0.24f;
                state_.envSettings.fogColor = {0.16f, 0.14f, 0.18f};
            }
            ImGui::SameLine();
            if (ImGui::SmallButton("Noon")) {
                dir.direction = {-0.35f, -1.0f, -0.25f};
                dir.color = {1.0f, 0.98f, 0.94f};
                dir.intensity = 1.15f;
                dir.ambientStrength = 0.22f;
                state_.envSettings.fogColor = {0.18f, 0.24f, 0.34f};
            }
            ImGui::SameLine();
            if (ImGui::SmallButton("Sunset")) {
                dir.direction = {0.75f, -0.28f, -0.45f};
                dir.color = {1.0f, 0.58f, 0.34f};
                dir.intensity = 1.0f;
                dir.ambientStrength = 0.20f;
                state_.envSettings.fogColor = {0.20f, 0.11f, 0.12f};
            }
            ImGui::SameLine();
            if (ImGui::SmallButton("Midnight")) {
                dir.direction = {-0.2f, -0.8f, 0.3f};
                dir.color = {0.38f, 0.48f, 0.78f};
                dir.intensity = 0.32f;
                dir.ambientStrength = 0.12f;
                state_.envSettings.fogColor = {0.03f, 0.04f, 0.07f};
            }
            ImGui::DragFloat3("Sun Direction", &dir.direction.x, 0.02f);
            ImGui::ColorEdit3("Sun Color", &dir.color.x);
            ImGui::SliderFloat("Sun Energy", &dir.intensity, 0.0f, 3.0f);
            ImGui::SliderFloat("Ambient", &dir.ambientStrength, 0.0f, 1.0f);
        }
        if (ImGui::CollapsingHeader("Point Light & Weather", ImGuiTreeNodeFlags_DefaultOpen)) {
            auto& pt = scene.GetPointLight();
            ImGui::DragFloat3("Location", &pt.position.x, 0.05f);
            ImGui::ColorEdit3("Color", &pt.color.x);
            ImGui::SliderFloat("Power", &pt.intensity, 0.0f, 5.0f);
            ImGui::Separator();
            const char* weatherItems[] = {"Clear", "Rain", "Storm (Lightning)", "Snow", "Ash"};
            ImGui::Combo("Weather", &state_.weatherPresetIndex, weatherItems, 5);
            ImGui::SliderFloat("Weather Intensity", &state_.weatherIntensity, 0.0f, 1.0f);
            ImGui::Checkbox("Volumetric Fog", &state_.envSettings.fogEnabled);
            ImGui::ColorEdit3("Fog Color", &state_.envSettings.fogColor.x);
            ImGui::SliderFloat("Fog Density", &state_.envSettings.fogDensity, 0.0f, 0.15f, "%.3f");
            ImGui::SliderFloat("Fog Height Falloff", &state_.envSettings.fogHeightFalloff, 0.0f, 1.0f);
        }
    } else if (state_.propertiesTab == PropertiesTab::Render) {
        if (ImGui::CollapsingHeader("Shading & Post-Processing", ImGuiTreeNodeFlags_DefaultOpen)) {
            const char* styleItems[] = {"Realistic Cinematic", "Anime Cel + Outlines", "3D Cartoon", "Minecraft Voxel"};
            int styleIdx = static_cast<int>(state_.envSettings.style);
            if (ImGui::Combo("Engine Style", &styleIdx, styleItems, 4)) {
                state_.envSettings.style = static_cast<renderer::VisualStyle>(styleIdx);
            }
            ImGui::Checkbox("HDR Bloom", &state_.envSettings.bloomEnabled);
            ImGui::SliderFloat("Bloom Mix", &state_.envSettings.bloomIntensity, 0.0f, 1.5f);
            ImGui::SliderFloat("Bloom Knee", &state_.envSettings.bloomThreshold, 0.2f, 3.0f);
            ImGui::Checkbox("God Rays (Light Shafts)", &state_.envSettings.godRaysEnabled);
            ImGui::SliderFloat("God Ray Intensity", &state_.envSettings.godRayIntensity, 0.0f, 1.0f);
            ImGui::Separator();
            ImGui::SliderFloat("Exposure", &state_.envSettings.exposure, 0.3f, 2.5f);
            ImGui::SliderFloat("Contrast", &state_.envSettings.contrast, 0.7f, 1.5f);
            ImGui::SliderFloat("Saturation", &state_.envSettings.saturation, 0.0f, 1.8f);
            ImGui::SliderFloat("Vignette", &state_.envSettings.vignetteStrength, 0.0f, 0.6f);
            ImGui::SliderFloat("Chromatic Aberration", &state_.envSettings.chromaticAberration, 0.0f, 0.01f, "%.4f");
            ImGui::SliderFloat("Film Grain", &state_.envSettings.filmGrain, 0.0f, 0.12f, "%.3f");
        }
    }

    ImGui::End();
}

void EditorUI::DrawAssetBrowserPanel(scene::Scene& scene) {
    if (!ImGui::Begin("Asset Browser", &state_.showAssetBrowserPanel)) {
        ImGui::End();
        return;
    }

    if (ImGui::Button("Up") && state_.assetBrowserDir.has_parent_path()) {
        state_.assetBrowserDir = state_.assetBrowserDir.parent_path();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputTextWithHint("##AssetFilter", "Filter files...", assetFilter_, sizeof(assetFilter_));
    ImGui::TextDisabled("%s", state_.assetBrowserDir.string().c_str());
    ImGui::Separator();

    ImGui::BeginChild("##AssetBrowserScroll", ImVec2(0.0f, 0.0f), false);
    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(state_.assetBrowserDir, ec)) {
        const std::string name = entry.path().filename().string();
        if (name == ".git" || name == "build") {
            continue;
        }
        if (!ContainsCaseInsensitive(name, assetFilter_)) {
            continue;
        }
        if (entry.is_directory()) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.78f, 1.0f, 1.0f));
            const bool clicked = ImGui::Selectable(("[DIR] " + name).c_str());
            ImGui::PopStyleColor();
            if (clicked) {
                state_.assetBrowserDir = entry.path();
            }
        } else {
            const auto ext = entry.path().extension().string();
            const char* tag = (ext == ".json") ? "[SCENE]" : (ext == ".wav" ? "[WAV]" : "[FILE]");
            if (ImGui::Selectable((std::string(tag) + " " + name).c_str())) {
                if (ext == ".json") {
                    if (scene::SceneSerializer::LoadFromFile(entry.path().string(), scene)) {
                        state_.sceneFilePath = entry.path().string();
                        state_.statusMessage = "Loaded " + name;
                    }
                }
            }
        }
    }
    ImGui::EndChild();

    ImGui::End();
}

void EditorUI::DrawAiAssistantPanel(scene::Scene& scene, video::Timeline* timeline) {
    if (!ImGui::Begin("AI Story & Scene Assistant", &state_.showAiAssistantPanel)) {
        ImGui::End();
        return;
    }

    ImGui::TextColored(ImVec4(0.91f, 0.56f, 0.16f, 1.0f), "Prompt-to-Scene & AI Assistance");
    ImGui::InputTextMultiline("##AIPrompt", aiPrompt_, sizeof(aiPrompt_), ImVec2(-1.0f, 72.0f));

    if (ImGui::Button("Generate Editable Story Scene")) {
        const auto plan = ai::StoryGenerator::GeneratePlanFromPrompt(aiPrompt_);
        video::Timeline tempTimeline;
        animation::AnimationClip tempClip;
        video::Timeline* targetTimeline = timeline ? timeline : &tempTimeline;
        ai::StoryGenerator::BuildEditableProjectFromPlan(plan, scene, *targetTimeline, tempClip);
        state_.envSettings.style = plan.primaryStyle;
        state_.statusMessage = "AI generated story: " + plan.title;
    }
    ImGui::SameLine();
    if (ImGui::Button("Suggest Storm Mood")) {
        state_.weatherPresetIndex = 2;
        state_.weatherIntensity = 0.85f;
        state_.envSettings.fogEnabled = true;
        state_.statusMessage = "AI set Storm mood lighting & weather";
    }

    if (ImGui::Button("Add Block Hero")) {
        const auto rig = procedural::BlockCharacterBuilder::SpawnIntoScene(scene);
        scene.SetSelectedObject(rig.rootId);
        state_.statusMessage = "AI added Block Hero rig";
    }
    ImGui::SameLine();
    if (ImGui::Button("Add Cartoon Hero")) {
        const auto rig = procedural::CartoonCharacterBuilder::SpawnIntoScene(scene);
        scene.SetSelectedObject(rig.rootId);
        state_.statusMessage = "AI added Cartoon Hero rig";
    }

    ImGui::End();
}

void EditorUI::DrawExportDialog() {
    if (!ImGui::Begin("Render Animation (MP4)", &state_.showExportDialog, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::End();
        return;
    }

    const char* resItems[] = {
        video::VideoExporter::GetResolutionLabel(video::ResolutionPreset::HD_720p),
        video::VideoExporter::GetResolutionLabel(video::ResolutionPreset::FHD_1080p),
        video::VideoExporter::GetResolutionLabel(video::ResolutionPreset::QHD_1440p),
        video::VideoExporter::GetResolutionLabel(video::ResolutionPreset::UHD_4K),
        video::VideoExporter::GetResolutionLabel(video::ResolutionPreset::Vertical_1080x1920)
    };
    int resIdx = static_cast<int>(state_.exportSettings.resolutionPreset);
    if (ImGui::Combo("Resolution", &resIdx, resItems, 5)) {
        state_.exportSettings.resolutionPreset = static_cast<video::ResolutionPreset>(resIdx);
    }

    const char* fpsItems[] = {
        video::VideoExporter::GetFpsLabel(video::FpsPreset::FPS_24),
        video::VideoExporter::GetFpsLabel(video::FpsPreset::FPS_30),
        video::VideoExporter::GetFpsLabel(video::FpsPreset::FPS_60)
    };
    int fpsIdx = static_cast<int>(state_.exportSettings.fpsPreset);
    if (ImGui::Combo("Frame Rate", &fpsIdx, fpsItems, 3)) {
        state_.exportSettings.fpsPreset = static_cast<video::FpsPreset>(fpsIdx);
    }

    ImGui::SliderFloat("Duration (sec)", &state_.exportSettings.durationSeconds, 0.5f, 30.0f, "%.1f s");
    ImGui::SliderInt("Quality (CRF)", &state_.exportSettings.crf, 12, 32);

    char outBuf[256]{};
    std::strncpy(outBuf, state_.exportSettings.outputPath.c_str(), sizeof(outBuf) - 1);
    if (ImGui::InputText("Output File", outBuf, sizeof(outBuf))) {
        state_.exportSettings.outputPath = outBuf;
    }

    const auto dim = video::VideoExporter::ResolveDimensions(state_.exportSettings);
    ImGui::TextDisabled("Frames: %d (%dx%d @ %d FPS)", dim.totalFrames, dim.width, dim.height, dim.fps);

    if (ImGui::Button("Start MP4 Render")) {
        state_.exportRequested = true;
        state_.showExportDialog = false;
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel")) {
        state_.showExportDialog = false;
    }

    ImGui::End();
}

void EditorUI::DrawRecoveryDialog() {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(
        ImVec2(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y * 0.5f),
        ImGuiCond_Appearing,
        ImVec2(0.5f, 0.5f)
    );
    if (!ImGui::Begin("Recover Last Session", &state_.showRecoveryDialog, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }

    ImGui::TextColored(ImVec4(0.91f, 0.56f, 0.16f, 1.0f), "Autosave Snapshot Detected");
    ImGui::TextWrapped("An unsaved FRAMEFLOW autosave snapshot was found from a previous session.");
    ImGui::Spacing();

    if (ImGui::Button("Restore Scene")) {
        state_.recoverSnapshotRequested = true;
        state_.showRecoveryDialog = false;
    }
    ImGui::SameLine();
    if (ImGui::Button("Discard Snapshot")) {
        state_.discardSnapshotRequested = true;
        state_.showRecoveryDialog = false;
    }

    ImGui::End();
}

void EditorUI::DrawTimelinePanel(
    video::Timeline& timeline,
    animation::AnimationController* animController,
    core::CommandHistory* history
) {
    if (!ImGui::Begin("Timeline", &state_.showTimelinePanel, kDockedPaneFlags)) {
        ImGui::End();
        return;
    }

    static float pixelsPerSecond = 80.0f;

    if (ImGui::SmallButton("|<<")) {
        state_.isPlaying = false;
        timeline.SetPlayheadTime(0.0f);
        if (animController != nullptr) animController->Stop();
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("<F")) {
        timeline.StepFrames(-1);
        if (animController != nullptr) animController->SetTime(timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.0f));
    if (ImGui::SmallButton(state_.isPlaying ? " || " : " |> ")) {
        state_.isPlaying = !state_.isPlaying;
        if (animController != nullptr) {
            state_.isPlaying ? animController->Play() : animController->Pause();
        }
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    if (ImGui::SmallButton("F>")) {
        timeline.StepFrames(1);
        if (animController != nullptr) animController->SetTime(timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    const int currentFrame = static_cast<int>(timeline.GetPlayheadTime() * timeline.GetFps());
    ImGui::TextColored(ImVec4(0.38f, 0.68f, 0.98f, 1.0f), "Frame %d (%s)",
                       currentFrame, timeline.FormatTimecode(timeline.GetPlayheadTime()).c_str());

    ImGui::SameLine();
    if (ImGui::SmallButton("Split") && timeline.GetSelectedClip() != 0) {
        timeline.SplitClip(timeline.GetSelectedClip(), timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    if (ImGui::SmallButton("Undo") && history != nullptr) history->Undo();
    ImGui::SameLine();
    if (ImGui::SmallButton("Redo") && history != nullptr) history->Redo();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(95.0f);
    ImGui::SliderFloat("##TLZoom", &pixelsPerSecond, 30.0f, 200.0f, "%.0f px/s");

    ImGui::Separator();

    const float headerWidth = 175.0f;
    const float rowHeight = 28.0f;
    const float rulerHeight = 22.0f;

    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    const ImVec2 rulerMin(origin.x + headerWidth, origin.y);
    const ImVec2 rulerMax(origin.x + std::max(headerWidth + 50.0f, avail.x), origin.y + rulerHeight);
    drawList->AddRectFilled(rulerMin, rulerMax, IM_COL32(34, 34, 34, 255));

    const float totalSpanSec = std::max(10.0f, timeline.GetTotalDuration() + 2.0f);
    for (int halfSec = 0; halfSec <= static_cast<int>(totalSpanSec * 2.0f); ++halfSec) {
        const float x = rulerMin.x + (static_cast<float>(halfSec) * 0.5f) * pixelsPerSecond;
        if (x > rulerMax.x) break;
        const bool isWhole = (halfSec % 2 == 0);
        const float tickTop = isWhole ? rulerMin.y : (rulerMin.y + rulerHeight * 0.55f);
        drawList->AddLine(ImVec2(x, tickTop), ImVec2(x, rulerMax.y),
                          isWhole ? IM_COL32(105, 105, 105, 255) : IM_COL32(62, 62, 62, 255));
        if (isWhole) {
            char secLabel[16]{};
            std::snprintf(secLabel, sizeof(secLabel), "%df", static_cast<int>((halfSec / 2) * timeline.GetFps()));
            drawList->AddText(ImVec2(x + 4.0f, rulerMin.y + 3.0f), IM_COL32(205, 205, 205, 255), secLabel);
        }
    }

    ImGui::SetCursorScreenPos(rulerMin);
    ImGui::InvisibleButton("##TimelineRulerScrub", ImVec2(rulerMax.x - rulerMin.x, rulerHeight));
    if (ImGui::IsItemActive()) {
        const float mouseX = ImGui::GetMousePos().x;
        const float newTime = std::max(0.0f, (mouseX - rulerMin.x) / pixelsPerSecond);
        timeline.SetPlayheadTime(newTime);
        if (animController != nullptr) {
            animController->SetTime(newTime);
        }
    }

    float yCursor = origin.y + rulerHeight + 4.0f;
    for (auto& track : timeline.GetTracks()) {
        ImGui::SetCursorScreenPos(ImVec2(origin.x, yCursor));
        ImGui::PushID(static_cast<int>(track.id));
        const char* trackTag = "[SCN]";
        ImVec4 tagCol(0.38f, 0.68f, 0.98f, 1.0f);
        if (track.type == video::TrackType::Animation) {
            trackTag = "[ANM]";
            tagCol = ImVec4(0.45f, 0.84f, 0.48f, 1.0f);
        } else if (track.type == video::TrackType::Audio) {
            trackTag = "[AUD]";
            tagCol = ImVec4(0.91f, 0.56f, 0.16f, 1.0f);
        }
        ImGui::TextColored(tagCol, "%s", trackTag);
        ImGui::SameLine();
        ImGui::Text("%s", track.name.c_str());

        ImGui::SameLine(headerWidth - 66.0f);
        if (track.muted) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.52f, 0.12f, 1.0f));
        if (ImGui::SmallButton("M")) track.muted = !track.muted;
        if (track.muted) ImGui::PopStyleColor();
        ImGui::SameLine();
        if (track.soloed) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.0f));
        if (ImGui::SmallButton("S")) track.soloed = !track.soloed;
        if (track.soloed) ImGui::PopStyleColor();
        ImGui::SameLine();
        if (track.locked) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.22f, 0.22f, 1.0f));
        if (ImGui::SmallButton("L")) track.locked = !track.locked;
        if (track.locked) ImGui::PopStyleColor();

        const ImVec2 laneMin(origin.x + headerWidth, yCursor);
        const ImVec2 laneMax(rulerMax.x, yCursor + rowHeight - 2.0f);
        drawList->AddRectFilled(laneMin, laneMax, IM_COL32(34, 34, 34, 255), 2.0f);

        for (const auto& clip : track.clips) {
            const float x0 = laneMin.x + clip.startTime * pixelsPerSecond;
            const float x1 = laneMin.x + (clip.startTime + clip.duration) * pixelsPerSecond;
            const ImVec2 cMin(x0, laneMin.y + 2.0f);
            const ImVec2 cMax(std::max(x0 + 8.0f, x1), laneMax.y - 2.0f);

            const ImU32 fillCol = IM_COL32(
                static_cast<int>(clip.colorR * 255.0f),
                static_cast<int>(clip.colorG * 255.0f),
                static_cast<int>(clip.colorB * 255.0f),
                225
            );
            drawList->AddRectFilled(cMin, cMax, fillCol, 3.0f);
            const bool selected = (timeline.GetSelectedClip() == clip.id);
            drawList->AddRect(cMin, cMax, selected ? IM_COL32(232, 125, 13, 255) : IM_COL32(22, 22, 22, 255), 3.0f, 0, selected ? 2.0f : 1.0f);
            drawList->AddText(ImVec2(cMin.x + 6.0f, cMin.y + 4.0f), IM_COL32(245, 245, 245, 255), clip.name.c_str());

            ImGui::SetCursorScreenPos(cMin);
            ImGui::InvisibleButton(("##Clip" + std::to_string(clip.id)).c_str(), ImVec2(cMax.x - cMin.x, cMax.y - cMin.y));
            if (ImGui::IsItemClicked()) {
                timeline.SetSelectedClip(clip.id);
            }
            if (ImGui::IsItemHovered()) {
                ImGui::SetTooltip("%s\nStart: %.2fs | Duration: %.2fs", clip.name.c_str(), clip.startTime, clip.duration);
            }
        }

        ImGui::PopID();
        yCursor += rowHeight;
    }

    // Blender-style Blue Playhead Bar
    const float playheadX = rulerMin.x + timeline.GetPlayheadTime() * pixelsPerSecond;
    if (playheadX >= rulerMin.x && playheadX <= rulerMax.x) {
        drawList->AddRectFilled(
            ImVec2(playheadX - 10.0f, rulerMin.y + 1.0f),
            ImVec2(playheadX + 10.0f, rulerMin.y + 15.0f),
            IM_COL32(71, 114, 179, 255),
            3.0f
        );
        drawList->AddLine(
            ImVec2(playheadX, rulerMin.y + 14.0f),
            ImVec2(playheadX, std::max(rulerMax.y, yCursor)),
            IM_COL32(71, 114, 179, 255),
            2.0f
        );
    }

    ImGui::End();
}

void EditorUI::DrawStatusBar(const scene::Scene& scene, const video::Timeline* timeline, float deltaTime) {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    constexpr float barH = 24.0f;
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y + vp->WorkSize.y - barH), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, barH), ImGuiCond_Always);

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 3.0f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.11f, 0.11f, 0.11f, 1.00f));
    if (ImGui::Begin("##BlenderStatusBar", nullptr, flags)) {
        const float fps = (deltaTime > 0.0001f) ? (1.0f / deltaTime) : 0.0f;
        const float ms = deltaTime * 1000.0f;
        ImGui::TextColored(ImVec4(0.91f, 0.56f, 0.16f, 1.0f), "FRAMEFLOW");
        ImGui::SameLine();
        ImGui::TextDisabled("| Shading: %s | Objects: %zu", VisualStyleLabel(state_.envSettings.style), scene.GetObjectCount());
        if (timeline != nullptr) {
            ImGui::SameLine();
            ImGui::TextDisabled("| Frame %d", static_cast<int>(timeline->GetPlayheadTime() * timeline->GetFps()));
        }
        ImGui::SameLine();
        ImGui::TextDisabled("| %.1f FPS (%.1f ms)", fps, ms);
        ImGui::SameLine();
        ImGui::Text("| %s", state_.statusMessage.c_str());
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

ViewportFrameInfo EditorUI::DrawViewportPanel(
    scene::Scene& scene,
    animation::AnimationController* animController,
    unsigned int viewportTextureId,
    float deltaTime
) {
    ViewportFrameInfo info{};

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    const bool open = ImGui::Begin("3D Viewport", &state_.showViewportPanel, kDockedPaneFlags);
    ImGui::PopStyleVar();

    if (!open) {
        ImGui::End();
        return info;
    }

    // Blender-style Top Viewport Header
    ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 6.0f, ImGui::GetCursorPosY() + 4.0f));
    ImGui::TextDisabled("Object Mode");
    ImGui::SameLine();
    ImGui::TextDisabled("|");
    ImGui::SameLine();

    auto shadingPill = [&](const char* label, renderer::VisualStyle st) {
        const bool active = (state_.envSettings.style == st);
        if (active) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.0f));
        if (ImGui::SmallButton(label)) state_.envSettings.style = st;
        if (active) ImGui::PopStyleColor();
        ImGui::SameLine();
    };
    shadingPill("Rendered", renderer::VisualStyle::RealisticLit);
    shadingPill("Cel", renderer::VisualStyle::AnimeCel);
    shadingPill("Cartoon", renderer::VisualStyle::Cartoon3D);
    shadingPill("Voxel", renderer::VisualStyle::MinecraftVoxel);

    ImGui::TextDisabled("|");
    ImGui::SameLine();
    ImGui::Checkbox("Overlays", &state_.showGizmos);

    if (animController != nullptr && animController->GetDuration() > 0.0f) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110.0f);
        float t = animController->GetTime();
        if (ImGui::SliderFloat("##VPScrub", &t, 0.0f, animController->GetDuration(), "%.2fs")) {
            animController->SetTime(t);
        }
    }

    ImGui::SameLine();
    const float fps = (deltaTime > 0.0001f) ? (1.0f / deltaTime) : 0.0f;
    ImGui::TextDisabled("| %.0f fps | RMB: Fly, LMB: Select/Orbit", fps);

    const ImVec2 avail = ImGui::GetContentRegionAvail();
    constexpr float toolShelfW = 44.0f;
    info.width = std::max(1, static_cast<int>(avail.x - toolShelfW));
    info.height = std::max(1, static_cast<int>(avail.y));

    // Blender Left T-Panel Tool Shelf
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.14f, 0.14f, 0.14f, 0.96f));
    ImGui::BeginChild("##BlenderToolShelf", ImVec2(toolShelfW, avail.y), true);
    auto toolBtn = [&](const char* label, BlenderToolMode mode, const char* tip) {
        const bool active = (state_.activeTool == mode);
        if (active) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.28f, 0.45f, 0.70f, 1.0f));
        if (ImGui::Button(label, ImVec2(28.0f, 26.0f))) state_.activeTool = mode;
        if (active) ImGui::PopStyleColor();
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tip);
    };
    toolBtn("S", BlenderToolMode::Select, "Select Box (Click)");
    toolBtn("G", BlenderToolMode::Move, "Move (Grab)");
    toolBtn("R", BlenderToolMode::Rotate, "Rotate");
    toolBtn("Z", BlenderToolMode::Scale, "Scale");
    ImGui::Separator();
    if (ImGui::Button("+", ImVec2(28.0f, 26.0f))) {
        const auto id = scene.CreateObject("Cube");
        scene.FindObject(id)->render.meshType = scene::PrimitiveMeshType::Cube;
        scene.SetSelectedObject(id);
    }
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Quick Add Cube");
    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::SameLine(0.0f, 0.0f);
    const ImVec2 imagePos = ImGui::GetCursorScreenPos();
    if (viewportTextureId != 0) {
        ImGui::Image(
            static_cast<ImTextureID>(static_cast<uintptr_t>(viewportTextureId)),
            ImVec2(static_cast<float>(info.width), static_cast<float>(info.height)),
            ImVec2(0.0f, 1.0f),
            ImVec2(1.0f, 0.0f)
        );
    }

    info.hovered = ImGui::IsItemHovered();
    info.focused = ImGui::IsWindowFocused();

    if (info.hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        const ImVec2 mousePos = ImGui::GetMousePos();
        info.clickedForPick = true;
        info.clickLocalX = mousePos.x - imagePos.x;
        info.clickLocalY = mousePos.y - imagePos.y;
    }

    ImGui::End();
    return info;
}

}  // namespace frameflow::editor
