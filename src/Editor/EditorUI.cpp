#include "Editor/EditorUI.hpp"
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
        case scene::PrimitiveMeshType::None: return "None";
        case scene::PrimitiveMeshType::Cube: return "Cube";
        case scene::PrimitiveMeshType::Sphere: return "Sphere";
        case scene::PrimitiveMeshType::Plane: return "Plane";
        case scene::PrimitiveMeshType::Quad: return "Quad";
    }
    return "None";
}

const char* MeshTypeBadge(scene::PrimitiveMeshType type) {
    switch (type) {
        case scene::PrimitiveMeshType::None: return "[GRP]";
        case scene::PrimitiveMeshType::Cube: return "[CUBE]";
        case scene::PrimitiveMeshType::Sphere: return "[SPH]";
        case scene::PrimitiveMeshType::Plane: return "[PLN]";
        case scene::PrimitiveMeshType::Quad: return "[QUAD]";
    }
    return "[OBJ]";
}

const char* VisualStyleLabel(renderer::VisualStyle style) {
    switch (style) {
        case renderer::VisualStyle::RealisticLit: return "Realistic";
        case renderer::VisualStyle::AnimeCel: return "Anime Cel";
        case renderer::VisualStyle::Cartoon3D: return "Cartoon 3D";
        case renderer::VisualStyle::MinecraftVoxel: return "Minecraft";
    }
    return "Realistic";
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

void ApplyStudioDarkTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 5.0f;
    style.ChildRounding = 4.0f;
    style.FrameRounding = 4.0f;
    style.PopupRounding = 5.0f;
    style.ScrollbarRounding = 6.0f;
    style.GrabRounding = 10.0f;
    style.TabRounding = 4.0f;
    style.WindowBorderSize = 1.0f;
    style.FrameBorderSize = 1.0f;
    style.WindowPadding = ImVec2(9.0f, 9.0f);
    style.FramePadding = ImVec2(8.0f, 4.0f);
    style.ItemSpacing = ImVec2(8.0f, 6.0f);
    style.IndentSpacing = 16.0f;

    ImVec4* c = style.Colors;
    c[ImGuiCol_Text]                 = ImVec4(0.92f, 0.94f, 0.97f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.52f, 0.56f, 0.64f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
    c[ImGuiCol_ChildBg]              = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_PopupBg]              = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    c[ImGuiCol_Border]               = ImVec4(0.19f, 0.22f, 0.27f, 1.00f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.14f, 0.16f, 0.20f, 1.00f);
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.19f, 0.22f, 0.28f, 1.00f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.22f, 0.28f, 0.36f, 1.00f);
    c[ImGuiCol_TitleBg]              = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.12f, 0.14f, 0.18f, 1.00f);
    c[ImGuiCol_MenuBarBg]            = ImVec4(0.08f, 0.09f, 0.11f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.18f, 0.36f, 0.58f, 0.55f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.22f, 0.48f, 0.78f, 0.75f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.24f, 0.54f, 0.88f, 0.95f);
    c[ImGuiCol_Button]               = ImVec4(0.16f, 0.19f, 0.24f, 1.00f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.22f, 0.42f, 0.68f, 1.00f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.26f, 0.52f, 0.85f, 1.00f);
    c[ImGuiCol_SliderGrab]           = ImVec4(0.28f, 0.58f, 0.94f, 1.00f);
    c[ImGuiCol_SliderGrabActive]     = ImVec4(0.38f, 0.68f, 1.00f, 1.00f);
    c[ImGuiCol_CheckMark]            = ImVec4(0.32f, 0.68f, 1.00f, 1.00f);
    c[ImGuiCol_Tab]                  = ImVec4(0.11f, 0.13f, 0.16f, 1.00f);
    c[ImGuiCol_TabHovered]           = ImVec4(0.22f, 0.46f, 0.74f, 0.90f);
    c[ImGuiCol_TabSelected]          = ImVec4(0.18f, 0.38f, 0.64f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.18f, 0.21f, 0.26f, 1.00f);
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

    ApplyStudioDarkTheme();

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
    core::LogInfo("Editor", "Dear ImGui Studio editor initialized.");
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
    constexpr float statusBarHeight = 26.0f;
    const ImVec2 workSize(mainViewport->WorkSize.x, std::max(100.0f, mainViewport->WorkSize.y - statusBarHeight));
    const ImGuiCond layoutCond = state_.resetLayoutRequested ? ImGuiCond_Always : ImGuiCond_FirstUseEver;

    const float leftW = workSize.x * 0.21f;
    const float rightW = workSize.x * 0.26f;
    const float bottomH = workSize.y * 0.29f;
    const float centerW = std::max(100.0f, workSize.x - leftW - rightW);
    const float topH = std::max(100.0f, workSize.y - bottomH);

    if (state_.showHierarchyPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x, workPos.y), layoutCond);
        ImGui::SetNextWindowSize(ImVec2(leftW, topH), layoutCond);
        DrawHierarchyPanel(scene);
    }

    if (state_.showViewportPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + leftW, workPos.y), layoutCond);
        ImGui::SetNextWindowSize(ImVec2(centerW, topH), layoutCond);
        viewportInfo = DrawViewportPanel(animController, viewportTextureId, deltaTime);
    }

    if (state_.showInspectorPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + leftW + centerW, workPos.y), layoutCond);
        ImGui::SetNextWindowSize(ImVec2(rightW, workSize.y), layoutCond);
        DrawInspectorPanel(scene);
    }

    if (state_.showAssetBrowserPanel) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x, workPos.y + topH), layoutCond);
        ImGui::SetNextWindowSize(ImVec2(leftW, bottomH), layoutCond);
        DrawAssetBrowserPanel(scene);
    }

    if (state_.showTimelinePanel && timeline != nullptr) {
        ImGui::SetNextWindowPos(ImVec2(workPos.x + leftW, workPos.y + topH), layoutCond);
        ImGui::SetNextWindowSize(ImVec2(centerW, bottomH), layoutCond);
        DrawTimelinePanel(*timeline, animController, history);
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
        if (ImGui::MenuItem("Exit")) {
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

    if (ImGui::BeginMenu("Create")) {
        auto spawnPrimitive = [&](const char* name, scene::PrimitiveMeshType type) {
            const scene::ObjectId id = scene.CreateObject(name);
            if (auto* obj = scene.FindObject(id)) {
                obj->render.meshType = type;
                obj->render.useVertexColor = (type == scene::PrimitiveMeshType::Cube);
            }
            scene.SetSelectedObject(id);
            state_.statusMessage = std::string("Created ") + name;
        };

        if (ImGui::MenuItem("Cube")) spawnPrimitive("Cube", scene::PrimitiveMeshType::Cube);
        if (ImGui::MenuItem("Sphere")) spawnPrimitive("Sphere", scene::PrimitiveMeshType::Sphere);
        if (ImGui::MenuItem("Plane")) spawnPrimitive("Plane", scene::PrimitiveMeshType::Plane);
        if (ImGui::MenuItem("Quad")) spawnPrimitive("Quad", scene::PrimitiveMeshType::Quad);
        if (ImGui::MenuItem("Empty Object")) spawnPrimitive("Empty", scene::PrimitiveMeshType::None);
        ImGui::Separator();
        if (ImGui::MenuItem("Block Character Rig")) {
            const auto rig = procedural::BlockCharacterBuilder::SpawnIntoScene(scene);
            scene.SetSelectedObject(rig.rootId);
            state_.statusMessage = "Spawned Block Character Rig";
        }
        if (ImGui::MenuItem("Cartoon Character Rig")) {
            const auto rig = procedural::CartoonCharacterBuilder::SpawnIntoScene(scene);
            scene.SetSelectedObject(rig.rootId);
            state_.statusMessage = "Spawned Cartoon Character Rig";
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

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("3D Viewport", nullptr, &state_.showViewportPanel);
        ImGui::MenuItem("Scene Hierarchy", nullptr, &state_.showHierarchyPanel);
        ImGui::MenuItem("Properties Inspector", nullptr, &state_.showInspectorPanel);
        ImGui::MenuItem("Asset Browser", nullptr, &state_.showAssetBrowserPanel);
        ImGui::MenuItem("Timeline", nullptr, &state_.showTimelinePanel);
        ImGui::Separator();
        ImGui::MenuItem("Show Transform Gizmos", nullptr, &state_.showGizmos);
        if (ImGui::MenuItem("Reset Camera")) {
            cameraController.ResetCamera(scene.GetActiveCamera());
            state_.statusMessage = "Camera reset";
        }
        if (ImGui::MenuItem("Reset Default Layout")) {
            state_.resetLayoutRequested = true;
        }
        ImGui::Separator();
        if (ImGui::BeginMenu("Visual Style")) {
            if (ImGui::MenuItem("Realistic Cinematic", nullptr, state_.envSettings.style == renderer::VisualStyle::RealisticLit)) {
                state_.envSettings.style = renderer::VisualStyle::RealisticLit;
            }
            if (ImGui::MenuItem("Anime Cel + Outlines", nullptr, state_.envSettings.style == renderer::VisualStyle::AnimeCel)) {
                state_.envSettings.style = renderer::VisualStyle::AnimeCel;
            }
            if (ImGui::MenuItem("3D Cartoon", nullptr, state_.envSettings.style == renderer::VisualStyle::Cartoon3D)) {
                state_.envSettings.style = renderer::VisualStyle::Cartoon3D;
            }
            if (ImGui::MenuItem("Minecraft Voxel", nullptr, state_.envSettings.style == renderer::VisualStyle::MinecraftVoxel)) {
                state_.envSettings.style = renderer::VisualStyle::MinecraftVoxel;
            }
            ImGui::EndMenu();
        }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Render")) {
        if (ImGui::MenuItem("Export MP4...")) {
            state_.showExportDialog = true;
        }
        ImGui::EndMenu();
    }
}

void EditorUI::DrawHierarchyPanel(scene::Scene& scene) {
    if (!ImGui::Begin("Scene Hierarchy", &state_.showHierarchyPanel)) {
        ImGui::End();
        return;
    }

    if (ImGui::Button("+ Cube")) {
        const scene::ObjectId id = scene.CreateObject("Cube");
        scene.FindObject(id)->render.meshType = scene::PrimitiveMeshType::Cube;
        scene.SetSelectedObject(id);
    }
    ImGui::SameLine();
    if (ImGui::Button("+ Sphere")) {
        const scene::ObjectId id = scene.CreateObject("Sphere");
        auto* obj = scene.FindObject(id);
        obj->render.meshType = scene::PrimitiveMeshType::Sphere;
        obj->render.useVertexColor = false;
        scene.SetSelectedObject(id);
    }
    ImGui::SameLine();
    if (ImGui::Button("Dup") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        const scene::ObjectId copyId = scene.DuplicateObject(scene.GetSelectedObject(), true);
        if (copyId != scene::kInvalidObjectId) {
            scene.SetSelectedObject(copyId);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Del") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        scene.DestroyObject(scene.GetSelectedObject());
    }

    ImGui::SetNextItemWidth(-28.0f);
    ImGui::InputTextWithHint("##HierarchyFilter", "Search objects...", hierarchyFilter_, sizeof(hierarchyFilter_));
    ImGui::SameLine();
    if (ImGui::Button("X##ClearHier")) {
        hierarchyFilter_[0] = '\0';
    }
    ImGui::Separator();

    ImGui::BeginChild("##HierarchyTreeScroll", ImVec2(0.0f, 0.0f), false);
    const std::vector<scene::ObjectId> roots = scene.GetRootObjectIds();
    for (scene::ObjectId rootId : roots) {
        DrawHierarchyNode(scene, rootId);
    }

    if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered()) {
        scene.SetSelectedObject(scene::kInvalidObjectId);
    }
    ImGui::EndChild();

    ImGui::End();
}

void EditorUI::DrawHierarchyNode(scene::Scene& scene, scene::ObjectId id) {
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
    if (scene.GetSelectedObject() == id) {
        flags |= ImGuiTreeNodeFlags_Selected;
    }

    if (!obj->enabled) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.50f, 0.53f, 0.58f, 1.0f));
    }

    const bool opened = ImGui::TreeNodeEx(
        reinterpret_cast<void*>(static_cast<uintptr_t>(id)),
        flags,
        "%s %s",
        MeshTypeBadge(obj->render.meshType),
        obj->name.c_str()
    );

    if (!obj->enabled) {
        ImGui::PopStyleColor();
    }

    if (ImGui::IsItemClicked()) {
        scene.SetSelectedObject(id);
    }

    if (opened && !obj->childrenIds.empty()) {
        const std::vector<scene::ObjectId> children = obj->childrenIds;
        for (scene::ObjectId childId : children) {
            DrawHierarchyNode(scene, childId);
        }
        ImGui::TreePop();
    }
}

void EditorUI::DrawInspectorPanel(scene::Scene& scene) {
    if (!ImGui::Begin("Properties Inspector", &state_.showInspectorPanel)) {
        ImGui::End();
        return;
    }

    scene::SceneObject* obj = scene.FindObject(scene.GetSelectedObject());
    if (obj != nullptr) {
        ImGui::TextColored(ImVec4(0.45f, 0.78f, 1.0f, 1.0f), "%s", obj->name.c_str());
        ImGui::SameLine();
        ImGui::TextDisabled("(ID: %llu)", static_cast<unsigned long long>(obj->id));
        ImGui::Checkbox("Enabled", &obj->enabled);

        char nameBuf[128]{};
        std::strncpy(nameBuf, obj->name.c_str(), sizeof(nameBuf) - 1);
        if (ImGui::InputText("Name", nameBuf, sizeof(nameBuf))) {
            obj->name = nameBuf;
        }

        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
            math::Vec3 pos = obj->transform.GetPosition();
            math::Vec3 rot = obj->transform.GetRotationDegrees();
            math::Vec3 scl = obj->transform.GetScale();

            if (ImGui::DragFloat3("Position", &pos.x, 0.05f)) {
                obj->transform.SetPosition(pos);
            }
            if (ImGui::DragFloat3("Rotation", &rot.x, 0.5f)) {
                obj->transform.SetRotationDegrees(rot);
            }
            if (ImGui::DragFloat3("Scale", &scl.x, 0.05f, 0.01f, 100.0f)) {
                obj->transform.SetScale(scl);
            }
        }

        if (ImGui::CollapsingHeader("Render & Material", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::Checkbox("Visible", &obj->render.visible);

            const char* meshLabels[] = {"None", "Cube", "Sphere", "Plane", "Quad"};
            int meshIdx = static_cast<int>(obj->render.meshType);
            if (ImGui::Combo("Mesh", &meshIdx, meshLabels, 5)) {
                obj->render.meshType = static_cast<scene::PrimitiveMeshType>(meshIdx);
            }

            ImGui::ColorEdit3("Base Color", &obj->render.baseColor.x);
            ImGui::SliderFloat("Specular", &obj->render.specularStrength, 0.0f, 2.0f);
            ImGui::SliderFloat("Shininess", &obj->render.shininess, 2.0f, 128.0f);
            ImGui::Checkbox("Use Vertex Color", &obj->render.useVertexColor);
            ImGui::Checkbox("Use Checker Texture", &obj->render.useCheckerTexture);
            ImGui::TextDisabled("Mesh Type: %s", MeshTypeLabel(obj->render.meshType));
        }
    } else {
        ImGui::TextDisabled("No object selected. Click an object in the Viewport or Hierarchy.");
    }

    ImGui::Separator();
    if (ImGui::CollapsingHeader("Scene Lighting", ImGuiTreeNodeFlags_DefaultOpen)) {
        auto& dir = scene.GetDirectionalLight();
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
        ImGui::SliderFloat("Sun Intensity", &dir.intensity, 0.0f, 3.0f);
        ImGui::SliderFloat("Ambient", &dir.ambientStrength, 0.0f, 1.0f);

        ImGui::Separator();
        auto& pt = scene.GetPointLight();
        ImGui::DragFloat3("Point Position", &pt.position.x, 0.05f);
        ImGui::ColorEdit3("Point Color", &pt.color.x);
        ImGui::SliderFloat("Point Intensity", &pt.intensity, 0.0f, 5.0f);
    }

    if (ImGui::CollapsingHeader("Environment & Post-FX")) {
        const char* styleItems[] = {"Realistic Cinematic", "Anime Cel + Outlines", "3D Cartoon", "Minecraft Voxel"};
        int styleIdx = static_cast<int>(state_.envSettings.style);
        if (ImGui::Combo("Visual Style", &styleIdx, styleItems, 4)) {
            state_.envSettings.style = static_cast<renderer::VisualStyle>(styleIdx);
        }
        ImGui::Checkbox("HDR Bloom", &state_.envSettings.bloomEnabled);
        ImGui::SliderFloat("Bloom Intensity", &state_.envSettings.bloomIntensity, 0.0f, 1.5f);
        ImGui::SliderFloat("Bloom Threshold", &state_.envSettings.bloomThreshold, 0.2f, 3.0f);
        ImGui::Separator();
        ImGui::Checkbox("Atmospheric Fog", &state_.envSettings.fogEnabled);
        ImGui::ColorEdit3("Fog Color", &state_.envSettings.fogColor.x);
        ImGui::SliderFloat("Fog Density", &state_.envSettings.fogDensity, 0.0f, 0.15f, "%.3f");
        ImGui::Separator();
        ImGui::SliderFloat("Exposure", &state_.envSettings.exposure, 0.3f, 2.5f);
        ImGui::SliderFloat("Contrast", &state_.envSettings.contrast, 0.7f, 1.5f);
        ImGui::SliderFloat("Saturation", &state_.envSettings.saturation, 0.0f, 1.8f);
        ImGui::SliderFloat("Vignette", &state_.envSettings.vignetteStrength, 0.0f, 0.6f);
        ImGui::SliderFloat("Chromatic Aberration", &state_.envSettings.chromaticAberration, 0.0f, 0.01f, "%.4f");
        ImGui::SliderFloat("Film Grain", &state_.envSettings.filmGrain, 0.0f, 0.12f, "%.3f");
        ImGui::Separator();
        const char* weatherItems[] = {"Clear", "Rain", "Storm (Lightning)", "Snow", "Ash"};
        ImGui::Combo("Weather", &state_.weatherPresetIndex, weatherItems, 5);
        ImGui::SliderFloat("Weather Intensity", &state_.weatherIntensity, 0.0f, 1.0f);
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
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.82f, 1.0f, 1.0f));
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

void EditorUI::DrawExportDialog() {
    if (!ImGui::Begin("Export MP4", &state_.showExportDialog, ImGuiWindowFlags_AlwaysAutoResize)) {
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
    ImGui::TextDisabled("Total Frames: %d (%dx%d @ %d FPS)", dim.totalFrames, dim.width, dim.height, dim.fps);

    if (ImGui::Button("Start MP4 Export")) {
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
    if (!ImGui::Begin("Crash Recovery", &state_.showRecoveryDialog, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }

    ImGui::TextColored(ImVec4(1.0f, 0.80f, 0.30f, 1.0f), "Recovery Snapshot Found");
    ImGui::TextWrapped("An unsaved FRAMEFLOW autosave snapshot was detected from a previous session.");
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
    if (!ImGui::Begin("Timeline", &state_.showTimelinePanel)) {
        ImGui::End();
        return;
    }

    static float pixelsPerSecond = 80.0f;

    ImGui::PushStyleColor(ImGuiCol_Button, state_.isPlaying ? ImVec4(0.72f, 0.45f, 0.12f, 1.0f) : ImVec4(0.16f, 0.52f, 0.24f, 1.0f));
    if (ImGui::Button(state_.isPlaying ? "Pause##TL" : "Play##TL")) {
        state_.isPlaying = !state_.isPlaying;
        if (animController != nullptr) {
            state_.isPlaying ? animController->Play() : animController->Pause();
        }
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    if (ImGui::Button("Stop##TL")) {
        state_.isPlaying = false;
        timeline.SetPlayheadTime(0.0f);
        if (animController != nullptr) animController->Stop();
    }
    ImGui::SameLine();
    if (ImGui::Button("-1F")) {
        timeline.StepFrames(-1);
        if (animController != nullptr) animController->SetTime(timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    if (ImGui::Button("+1F")) {
        timeline.StepFrames(1);
        if (animController != nullptr) animController->SetTime(timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.45f, 0.85f, 1.0f, 1.0f), "%s", timeline.FormatTimecode(timeline.GetPlayheadTime()).c_str());

    ImGui::SameLine();
    if (ImGui::Button("Split") && timeline.GetSelectedClip() != 0) {
        timeline.SplitClip(timeline.GetSelectedClip(), timeline.GetPlayheadTime());
    }
    ImGui::SameLine();
    if (ImGui::Button("Undo") && history != nullptr) {
        history->Undo();
    }
    ImGui::SameLine();
    if (ImGui::Button("Redo") && history != nullptr) {
        history->Redo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(100.0f);
    ImGui::SliderFloat("Zoom", &pixelsPerSecond, 30.0f, 200.0f, "%.0f px/s");

    ImGui::Separator();

    const float headerWidth = 175.0f;
    const float rowHeight = 30.0f;
    const float rulerHeight = 24.0f;

    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    const ImVec2 rulerMin(origin.x + headerWidth, origin.y);
    const ImVec2 rulerMax(origin.x + std::max(headerWidth + 50.0f, avail.x), origin.y + rulerHeight);
    drawList->AddRectFilled(rulerMin, rulerMax, IM_COL32(28, 32, 40, 255));

    const float totalSpanSec = std::max(10.0f, timeline.GetTotalDuration() + 2.0f);
    for (int halfSec = 0; halfSec <= static_cast<int>(totalSpanSec * 2.0f); ++halfSec) {
        const float x = rulerMin.x + (static_cast<float>(halfSec) * 0.5f) * pixelsPerSecond;
        if (x > rulerMax.x) break;
        const bool isWhole = (halfSec % 2 == 0);
        const float tickTop = isWhole ? rulerMin.y : (rulerMin.y + rulerHeight * 0.55f);
        drawList->AddLine(ImVec2(x, tickTop), ImVec2(x, rulerMax.y),
                          isWhole ? IM_COL32(105, 115, 135, 255) : IM_COL32(65, 72, 85, 255));
        if (isWhole) {
            char secLabel[16]{};
            std::snprintf(secLabel, sizeof(secLabel), "%ds", halfSec / 2);
            drawList->AddText(ImVec2(x + 4.0f, rulerMin.y + 3.0f), IM_COL32(210, 218, 232, 255), secLabel);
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
        ImVec4 tagCol(0.38f, 0.72f, 1.0f, 1.0f);
        if (track.type == video::TrackType::Animation) {
            trackTag = "[ANM]";
            tagCol = ImVec4(0.42f, 0.88f, 0.58f, 1.0f);
        } else if (track.type == video::TrackType::Audio) {
            trackTag = "[AUD]";
            tagCol = ImVec4(0.95f, 0.68f, 0.28f, 1.0f);
        }
        ImGui::TextColored(tagCol, "%s", trackTag);
        ImGui::SameLine();
        ImGui::Text("%s", track.name.c_str());

        ImGui::SameLine(headerWidth - 66.0f);
        if (track.muted) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.52f, 0.12f, 1.0f));
        if (ImGui::SmallButton("M")) track.muted = !track.muted;
        if (track.muted) ImGui::PopStyleColor();
        ImGui::SameLine();
        if (track.soloed) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.58f, 0.82f, 1.0f));
        if (ImGui::SmallButton("S")) track.soloed = !track.soloed;
        if (track.soloed) ImGui::PopStyleColor();
        ImGui::SameLine();
        if (track.locked) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.72f, 0.22f, 0.22f, 1.0f));
        if (ImGui::SmallButton("L")) track.locked = !track.locked;
        if (track.locked) ImGui::PopStyleColor();

        const ImVec2 laneMin(origin.x + headerWidth, yCursor);
        const ImVec2 laneMax(rulerMax.x, yCursor + rowHeight - 2.0f);
        drawList->AddRectFilled(laneMin, laneMax, IM_COL32(22, 25, 31, 255), 2.0f);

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
            drawList->AddRectFilled(cMin, cMax, fillCol, 4.0f);
            const bool selected = (timeline.GetSelectedClip() == clip.id);
            drawList->AddRect(cMin, cMax, selected ? IM_COL32(255, 224, 90, 255) : IM_COL32(18, 20, 25, 255), 4.0f, 0, selected ? 2.0f : 1.0f);
            drawList->AddText(ImVec2(cMin.x + 6.0f, cMin.y + 5.0f), IM_COL32(255, 255, 255, 255), clip.name.c_str());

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

    const float playheadX = rulerMin.x + timeline.GetPlayheadTime() * pixelsPerSecond;
    if (playheadX >= rulerMin.x && playheadX <= rulerMax.x) {
        drawList->AddTriangleFilled(
            ImVec2(playheadX - 6.0f, rulerMin.y),
            ImVec2(playheadX + 6.0f, rulerMin.y),
            ImVec2(playheadX, rulerMin.y + 9.0f),
            IM_COL32(245, 78, 78, 255)
        );
        drawList->AddLine(
            ImVec2(playheadX, rulerMin.y),
            ImVec2(playheadX, std::max(rulerMax.y, yCursor)),
            IM_COL32(245, 78, 78, 255),
            2.0f
        );
    }

    ImGui::End();
}

void EditorUI::DrawStatusBar(const scene::Scene& scene, const video::Timeline* timeline, float deltaTime) {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    constexpr float barH = 26.0f;
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y + vp->WorkSize.y - barH), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, barH), ImGuiCond_Always);

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 4.0f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.06f, 0.07f, 0.09f, 1.00f));
    if (ImGui::Begin("##FrameFlowStatusBar", nullptr, flags)) {
        const float fps = (deltaTime > 0.0001f) ? (1.0f / deltaTime) : 0.0f;
        const float ms = deltaTime * 1000.0f;
        ImGui::TextColored(ImVec4(0.35f, 0.75f, 1.0f, 1.0f), "[%s]", VisualStyleLabel(state_.envSettings.style));
        ImGui::SameLine();
        ImGui::TextDisabled("| Objects: %zu", scene.GetObjectCount());
        if (timeline != nullptr) {
            ImGui::SameLine();
            ImGui::TextDisabled("| %s", timeline->FormatTimecode(timeline->GetPlayheadTime()).c_str());
        }
        ImGui::SameLine();
        ImGui::TextDisabled("| %.1f FPS (%.2f ms)", fps, ms);
        ImGui::SameLine();
        ImGui::Text("| %s", state_.statusMessage.c_str());
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();
}

ViewportFrameInfo EditorUI::DrawViewportPanel(
    animation::AnimationController* animController,
    unsigned int viewportTextureId,
    float deltaTime
) {
    ViewportFrameInfo info{};

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    const bool open = ImGui::Begin("3D Viewport", &state_.showViewportPanel);
    ImGui::PopStyleVar();

    if (!open) {
        ImGui::End();
        return info;
    }

    ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 8.0f, ImGui::GetCursorPosY() + 5.0f));
    ImGui::PushStyleColor(ImGuiCol_Button, state_.isPlaying ? ImVec4(0.72f, 0.45f, 0.12f, 1.0f) : ImVec4(0.16f, 0.52f, 0.24f, 1.0f));
    if (ImGui::Button(state_.isPlaying ? "Pause" : "Play")) {
        state_.isPlaying = !state_.isPlaying;
        if (animController != nullptr) {
            state_.isPlaying ? animController->Play() : animController->Pause();
        }
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    if (ImGui::Button("Stop") && animController != nullptr) {
        state_.isPlaying = false;
        animController->Stop();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Gizmos", &state_.showGizmos);

    ImGui::SameLine();
    ImGui::SetNextItemWidth(115.0f);
    const char* styleItems[] = {"Realistic", "Anime Cel", "Cartoon 3D", "Minecraft"};
    int styleIdx = static_cast<int>(state_.envSettings.style);
    if (ImGui::Combo("##ViewportStyle", &styleIdx, styleItems, 4)) {
        state_.envSettings.style = static_cast<renderer::VisualStyle>(styleIdx);
    }

    if (animController != nullptr && animController->GetDuration() > 0.0f) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(130.0f);
        float t = animController->GetTime();
        if (ImGui::SliderFloat("##AnimScrub", &t, 0.0f, animController->GetDuration(), "t=%.2fs")) {
            animController->SetTime(t);
        }
    }

    ImGui::SameLine();
    const float fps = (deltaTime > 0.0001f) ? (1.0f / deltaTime) : 0.0f;
    ImGui::TextDisabled("| %.0f FPS", fps);

    const ImVec2 avail = ImGui::GetContentRegionAvail();
    info.width = std::max(1, static_cast<int>(avail.x));
    info.height = std::max(1, static_cast<int>(avail.y));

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
