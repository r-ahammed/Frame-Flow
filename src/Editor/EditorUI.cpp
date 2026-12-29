#include "Editor/EditorUI.hpp"
#include "Core/Logger.hpp"
#include "Scene/SceneSerializer.hpp"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <algorithm>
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

void ApplyDarkTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 3.0f;
    style.TabRounding = 3.0f;
    style.WindowPadding = ImVec2(8.0f, 8.0f);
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

    ApplyDarkTheme();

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
    core::LogInfo("Editor", "Dear ImGui editor initialized.");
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
        DrawMenuBar(scene, cameraController, history);
        ImGui::EndMainMenuBar();
    }

    const ImGuiViewport* mainViewport = ImGui::GetMainViewport();
    const ImVec2 workPos = mainViewport->WorkPos;
    const ImVec2 workSize = mainViewport->WorkSize;
    const ImGuiCond layoutCond = state_.resetLayoutRequested ? ImGuiCond_Always : ImGuiCond_FirstUseEver;

    const float leftW = workSize.x * 0.20f;
    const float rightW = workSize.x * 0.25f;
    const float bottomH = workSize.y * 0.28f;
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

void EditorUI::DrawMenuBar(scene::Scene& scene, scene::CameraController& cameraController, core::CommandHistory* history) {
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New Empty Scene")) {
            scene.Clear();
            state_.statusMessage = "Cleared scene.";
        }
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
        }
        if (ImGui::MenuItem("Reset Default Layout")) {
            state_.resetLayoutRequested = true;
        }
        ImGui::Separator();
        if (ImGui::BeginMenu("Visual Style")) {
            if (ImGui::MenuItem("Realistic Cinematic", nullptr, state_.visualStyle == renderer::VisualStyle::RealisticLit)) {
                state_.visualStyle = renderer::VisualStyle::RealisticLit;
            }
            if (ImGui::MenuItem("Anime Cel + Outlines", nullptr, state_.visualStyle == renderer::VisualStyle::AnimeCel)) {
                state_.visualStyle = renderer::VisualStyle::AnimeCel;
            }
            if (ImGui::MenuItem("3D Cartoon", nullptr, state_.visualStyle == renderer::VisualStyle::Cartoon3D)) {
                state_.visualStyle = renderer::VisualStyle::Cartoon3D;
            }
            if (ImGui::MenuItem("Minecraft Voxel", nullptr, state_.visualStyle == renderer::VisualStyle::MinecraftVoxel)) {
                state_.visualStyle = renderer::VisualStyle::MinecraftVoxel;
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

    ImGui::Separator();
    ImGui::TextDisabled("Objects: %zu | %s", scene.GetObjectCount(), state_.statusMessage.c_str());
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
    if (ImGui::Button("Duplicate") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        const scene::ObjectId copyId = scene.DuplicateObject(scene.GetSelectedObject(), true);
        if (copyId != scene::kInvalidObjectId) {
            scene.SetSelectedObject(copyId);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Delete") && scene.GetSelectedObject() != scene::kInvalidObjectId) {
        scene.DestroyObject(scene.GetSelectedObject());
    }

    ImGui::Separator();

    const std::vector<scene::ObjectId> roots = scene.GetRootObjectIds();
    for (scene::ObjectId rootId : roots) {
        DrawHierarchyNode(scene, rootId);
    }

    if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered()) {
        scene.SetSelectedObject(scene::kInvalidObjectId);
    }

    ImGui::End();
}

void EditorUI::DrawHierarchyNode(scene::Scene& scene, scene::ObjectId id) {
    const scene::SceneObject* obj = scene.FindObject(id);
    if (obj == nullptr) {
        return;
    }

    ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
    if (obj->childrenIds.empty()) {
        flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    }
    if (scene.GetSelectedObject() == id) {
        flags |= ImGuiTreeNodeFlags_Selected;
    }

    const bool opened = ImGui::TreeNodeEx(
        reinterpret_cast<void*>(static_cast<uintptr_t>(id)),
        flags,
        "%s",
        obj->name.c_str()
    );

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
        ImGui::Text("Selected Object (ID: %llu)", static_cast<unsigned long long>(obj->id));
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
    ImGui::TextWrapped("%s", state_.assetBrowserDir.string().c_str());
    ImGui::Separator();

    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(state_.assetBrowserDir, ec)) {
        const std::string name = entry.path().filename().string();
        if (name == ".git" || name == "build") {
            continue;
        }
        if (entry.is_directory()) {
            if (ImGui::Selectable(("[DIR] " + name).c_str())) {
                state_.assetBrowserDir = entry.path();
            }
        } else {
            if (ImGui::Selectable(name.c_str())) {
                if (entry.path().extension() == ".json") {
                    if (scene::SceneSerializer::LoadFromFile(entry.path().string(), scene)) {
                        state_.sceneFilePath = entry.path().string();
                        state_.statusMessage = "Loaded " + name;
                    }
                }
            }
        }
    }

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

    if (ImGui::Button(state_.isPlaying ? "Pause##TL" : "Play##TL")) {
        state_.isPlaying = !state_.isPlaying;
        if (animController != nullptr) {
            state_.isPlaying ? animController->Play() : animController->Pause();
        }
    }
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
    ImGui::Text("Time: %s", timeline.FormatTimecode(timeline.GetPlayheadTime()).c_str());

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
    ImGui::SetNextItemWidth(110.0f);
    ImGui::SliderFloat("Zoom", &pixelsPerSecond, 30.0f, 200.0f, "%.0f px/s");

    ImGui::Separator();

    const float headerWidth = 150.0f;
    const float rowHeight = 28.0f;
    const float rulerHeight = 22.0f;

    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    ImDrawList* drawList = ImGui::GetWindowDrawList();

    // Ruler background
    const ImVec2 rulerMin(origin.x + headerWidth, origin.y);
    const ImVec2 rulerMax(origin.x + std::max(headerWidth + 50.0f, avail.x), origin.y + rulerHeight);
    drawList->AddRectFilled(rulerMin, rulerMax, IM_COL32(35, 38, 45, 255));

    const float totalSpanSec = std::max(10.0f, timeline.GetTotalDuration() + 2.0f);
    for (int s = 0; s <= static_cast<int>(totalSpanSec); ++s) {
        const float x = rulerMin.x + static_cast<float>(s) * pixelsPerSecond;
        if (x > rulerMax.x) break;
        drawList->AddLine(ImVec2(x, rulerMin.y), ImVec2(x, rulerMax.y), IM_COL32(90, 95, 110, 255));
        char secLabel[16]{};
        std::snprintf(secLabel, sizeof(secLabel), "%ds", s);
        drawList->AddText(ImVec2(x + 3.0f, rulerMin.y + 3.0f), IM_COL32(200, 205, 215, 255), secLabel);
    }

    // Click/drag on ruler to scrub playhead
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

    // Tracks
    float yCursor = origin.y + rulerHeight + 4.0f;
    for (auto& track : timeline.GetTracks()) {
        ImGui::SetCursorScreenPos(ImVec2(origin.x, yCursor));
        ImGui::PushID(static_cast<int>(track.id));
        ImGui::Text("%s", track.name.c_str());
        ImGui::SameLine(headerWidth - 62.0f);
        if (ImGui::SmallButton(track.muted ? "M*" : "M")) track.muted = !track.muted;
        ImGui::SameLine();
        if (ImGui::SmallButton(track.soloed ? "S*" : "S")) track.soloed = !track.soloed;
        ImGui::SameLine();
        if (ImGui::SmallButton(track.locked ? "L*" : "L")) track.locked = !track.locked;

        const ImVec2 laneMin(origin.x + headerWidth, yCursor);
        const ImVec2 laneMax(rulerMax.x, yCursor + rowHeight - 2.0f);
        drawList->AddRectFilled(laneMin, laneMax, IM_COL32(26, 28, 34, 255));

        for (const auto& clip : track.clips) {
            const float x0 = laneMin.x + clip.startTime * pixelsPerSecond;
            const float x1 = laneMin.x + (clip.startTime + clip.duration) * pixelsPerSecond;
            const ImVec2 cMin(x0, laneMin.y + 2.0f);
            const ImVec2 cMax(std::max(x0 + 6.0f, x1), laneMax.y - 2.0f);

            const ImU32 fillCol = IM_COL32(
                static_cast<int>(clip.colorR * 255.0f),
                static_cast<int>(clip.colorG * 255.0f),
                static_cast<int>(clip.colorB * 255.0f),
                220
            );
            drawList->AddRectFilled(cMin, cMax, fillCol, 3.0f);
            const bool selected = (timeline.GetSelectedClip() == clip.id);
            drawList->AddRect(cMin, cMax, selected ? IM_COL32(255, 220, 80, 255) : IM_COL32(20, 22, 26, 255), 3.0f, 0, selected ? 2.0f : 1.0f);
            drawList->AddText(ImVec2(cMin.x + 5.0f, cMin.y + 4.0f), IM_COL32(255, 255, 255, 255), clip.name.c_str());

            ImGui::SetCursorScreenPos(cMin);
            ImGui::InvisibleButton(("##Clip" + std::to_string(clip.id)).c_str(), ImVec2(cMax.x - cMin.x, cMax.y - cMin.y));
            if (ImGui::IsItemClicked()) {
                timeline.SetSelectedClip(clip.id);
            }
        }

        ImGui::PopID();
        yCursor += rowHeight;
    }

    // Playhead line across all tracks
    const float playheadX = rulerMin.x + timeline.GetPlayheadTime() * pixelsPerSecond;
    if (playheadX >= rulerMin.x && playheadX <= rulerMax.x) {
        drawList->AddLine(
            ImVec2(playheadX, rulerMin.y),
            ImVec2(playheadX, std::max(rulerMax.y, yCursor)),
            IM_COL32(240, 75, 75, 255),
            2.0f
        );
    }

    ImGui::End();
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

    ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 6.0f, ImGui::GetCursorPosY() + 4.0f));
    if (ImGui::Button(state_.isPlaying ? "Pause" : "Play")) {
        state_.isPlaying = !state_.isPlaying;
        if (animController != nullptr) {
            if (state_.isPlaying) {
                animController->Play();
            } else {
                animController->Pause();
            }
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Stop") && animController != nullptr) {
        state_.isPlaying = false;
        animController->Stop();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Gizmos", &state_.showGizmos);

    if (animController != nullptr && animController->GetDuration() > 0.0f) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(160.0f);
        float t = animController->GetTime();
        if (ImGui::SliderFloat("##AnimScrub", &t, 0.0f, animController->GetDuration(), "t=%.2fs")) {
            animController->SetTime(t);
        }
    }

    ImGui::SameLine();
    const float fps = (deltaTime > 0.0001f) ? (1.0f / deltaTime) : 0.0f;
    ImGui::TextDisabled("| %.1f FPS | RMB: Fly, LMB-Drag: Orbit, Scroll: Zoom", fps);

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
