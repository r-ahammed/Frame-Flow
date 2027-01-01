# FRAMEFLOW_MASTER.md — FRAMEFLOW Project Master Documentation

> **PERMANENT SOURCE OF TRUTH**
> Every AI coding agent (regardless of provider, model, or environment) MUST read this document before starting any work on **FRAMEFLOW**, and MUST update this document before ending every development session.

**Document Version:** 1.17.0
**Created:** 29-12-2026
**Last Updated:** 29-12-2026
**Project Root:** `c:\FrameFlow`

---

## Quick Navigation

- [0. CURRENT DEVELOPMENT STATE](#current-development-state)
- [1. PROJECT IDENTITY](#1-project-identity)
- [2. SUPPORTED VIDEO STYLES](#2-supported-video-styles)
- [3. HARDWARE AND DEVELOPMENT ENVIRONMENT](#3-hardware-and-development-environment)
- [4. TECHNOLOGY STACK](#4-technology-stack)
- [5. OVERALL APPLICATION ARCHITECTURE](#5-overall-application-architecture)
- [6. EDITABLE PROJECT ARCHITECTURE](#6-editable-project-architecture)
- [7. COMPLETE DEVELOPMENT ROADMAP](#7-complete-development-roadmap)
- [8. PROJECT STATUS SYSTEM & PROGRESS SUMMARY](#8-project-status-system--progress-summary)
- [9. AI AGENT ACTIVITY LOG](#ai-agent-activity-log)
- [10. TECHNICAL DECISION LOG](#10-technical-decision-log)
- [11. BUG AND ISSUE TRACKER](#11-bug-and-issue-tracker)
- [12. DEVELOPMENT RULES FOR ALL AI AGENTS](#12-development-rules-for-all-ai-agents)
- [13. MANDATORY END-OF-SESSION UPDATE PROTOCOL](#13-mandatory-end-of-session-update-protocol)
- [14. PROJECT FILE STRUCTURE](#14-project-file-structure)
- [15. DEVELOPMENT PHILOSOPHY](#15-development-philosophy)
- [16. IMPORTANT DOCUMENT MAINTENANCE RULES](#16-important-document-maintenance-rules)
- [17. DOCUMENTATION ARCHITECTURE EVALUATION](#17-documentation-architecture-evaluation)

---

## CURRENT DEVELOPMENT STATE

- **Current track:** All 15 Tracks Completed (Track 1 – Track 15)
- **Current project:** Project 136 — FRAMEFLOW Release (136 / 136 Complete)
- **Current task:** Upgraded `external/imgui` to `ocornut/imgui` `docking` branch, enabled `ImGuiConfigFlags_DockingEnable`, and configured `DockSpace` + `DockBuilder` Blender-style default split layout (`3D Viewport`, `Timeline`, `Outliner`, `Properties`) with native connected splitters and tear-off/re-docking support, completing **Project 28 — Main Editor Layout** (**136 / 136 projects completed — 100.0%**). Verified both Debug (`build/`, 4.99s) and Release (`build_release/`, 3.07s) with **32/32 CTest suites passing (`100%`)** and clean `FRAMEFLOW.exe` runtime launch/close.
- **Engine implementation status:** 32 CTest suites passing (`100%`) in both Debug and Release, 11 modular CMake libraries (`Core`, `Platform`, `Renderer`, `Scene`, `Animation`, `Video`, `Procedural`, `Assets`, `Audio`, `AI`, `Editor`), 4-pass HDR/Shadow/Bloom/Height-Fog/God-Rays/Cel+Outline/ACES + PBR Metallic/Roughness + Anime Material/Chromatic Aberration/Film Grain/Grading + GPU SkinnedMesh + `InstancedBatch` renderer, `WeatherSystem` + `ParticleSystem`, `FractureDebrisSystem`, `VoxelChunkManager`, `ProceduralNodeGraph`, `AssetCache`, `DependencyGraph`, `TransformGizmo`, `CinematicCameraRig`, `CharacterEntity`, `Skeleton` + `RetargetByPartName`, `PoseLibrary`, `CharacterInteractionSystem`, `CharacterLocomotion`, `FacialExpressionController` + `FacialAnimationTrack` + `StylizedActionBuilder`, `BlockCharacterBuilder`, `CartoonCharacterBuilder`, `WorldGenerator` (6 presets), `AudioMixer` + `AudioCueLibrary` + `AudioEnvelope`, `StoryGenerator` + AI Assistant UI, `RenderQueue`, `FrameCache`, `AutosaveManager` + Crash Recovery UI, Dear ImGui Docking Blender-style editor, and FFmpeg MP4 export verified.
- **Last completed project:** Project 28 — Main Editor Layout (01-01-2027)
- **Next project:** None — All 136 Roadmap Projects Completed (Maintenance & Feature Polishing)

### NEXT TASK

**Post-Roadmap — All 136 / 136 Projects Completed**

**Task:**
All 15 tracks (136 / 136 projects) are implemented, verified, and passing `32/32` CTest suites in both Debug and Release. Future sessions can focus on user-directed polishing, custom content packs, or performance profiling.

**Expected result:**
Maintain `32/32` passing CTest suites, zero memory/GL leaks, and clean Debug & Release builds.

---

## 1. PROJECT IDENTITY

- **Project Name:** FRAMEFLOW
- **Project Type:** Native Windows procedural video-generation engine with an integrated video editor
- **Primary Programming Language:** C++
- **Graphics API:** OpenGL
- **Development Environment:** Windows 11 and Antigravity

### Core Purpose

FRAMEFLOW is intended to become a general-purpose procedural animation and video-generation application. Its purpose is to enable users to create complete animated videos using:

- Procedural graphics
- 2D and 3D environments
- Characters and skeletal rigs
- Character animations
- Cameras and cinematic camera choreography
- Lighting and atmospheric systems
- Materials and style-specific shaders
- Visual effects and particles
- Audio (music, voiceovers, sound effects)
- Procedural world generation
- Automated story-to-scene generation

### Non-Negotiable Core Requirement: Full Editability

Every generated project **must remain editable**.

FRAMEFLOW must not behave like a black-box text-to-MP4 generator that discards intermediate structure. The application must preserve the underlying scene, object, animation, camera, lighting, material, and audio data so users can inspect and modify any individual element without regenerating the entire video.

---

## 2. SUPPORTED VIDEO STYLES

FRAMEFLOW must support four primary visual styles. The architecture should allow all four styles to share core engine systems (scene graph, transforms, animation, timeline, audio, export, serialization) while supporting style-specific rendering passes, shaders, materials, generators, and character systems.

### A. Minecraft-style Animation
- Block-based (voxel/chunk) environments
- Minecraft-style characters and rigs
- Character movement and locomotion
- Character interactions and item/world interactions
- Survival stories and narrative templates
- Cinematic camera movements
- Long-form animated videos

### B. Anime-style Animation
- Anime characters
- Cel shading (quantized/toon lighting)
- Character outlines (inverted hull / edge detection)
- Facial expressions (blendshapes / UV / bone rigs)
- Stylized environments
- Dynamic action scenes

### C. 3D Cartoon Animation
- Stylized cartoon characters
- Cartoon materials and expressive shading
- Comedy and adventure storytelling
- Character interactions
- Animated stylized environments

### D. Realistic Cinematic Animation
- Realistic environments (e.g., zombie apocalypse, abandoned cities, military environments)
- Survival stories
- Atmospheric effects (fog, volumetric/weather approximations tuned for 4 GB VRAM)
- Cinematic lighting and cameras (depth of field, motion/camera shake, color grading)

---

## 3. HARDWARE AND DEVELOPMENT ENVIRONMENT

### Target & Development Hardware Specifications
- **Laptop:** ASUS TUF F15
- **CPU:** Intel Core i5, 11th generation
- **GPU:** NVIDIA RTX 3050 Laptop GPU
- **VRAM:** 4 GB
- **RAM:** 16 GB
- **Operating System:** Windows 11

### Development Environment
- **IDE / Agent Platform:** Antigravity
- **Build System:** CMake
- **Workflow:** VS Code-compatible workflow
- **Observed Local CLI Tools & MSYS2 UCRT64 Packages (checked 29-12-2026):**
  - `cmake`: `C:\msys64\ucrt64\bin\cmake.exe` (`cmake version 4.5.2`) — tested & working
  - `g++`: `C:\msys64\ucrt64\bin\g++.exe` (`g++.exe (Rev9, Built by MSYS2 project) 16.2.0`) — tested & working
  - `ninja`: `C:\msys64\ucrt64\bin\ninja.exe` (`1.13.2`) — tested & working
  - `glfw3`: Installed in MSYS2 UCRT64 (`C:\msys64\ucrt64\lib\cmake\glfw3`, `include\GLFW\glfw3.h`, `bin\glfw3.dll`) — integrated & tested
  - `glm`, `assimp-6.0`, `OpenAL`: Installed in MSYS2 UCRT64 (`C:\msys64\ucrt64\include\` & `lib\cmake\`) — on disk, not yet integrated
  - `git`: `C:\Program Files\Git\cmd\git.exe` (found on PATH)
  - `ffmpeg`: `C:\ffmpeg-9.1-essentials_build\bin\ffmpeg.exe` (found on PATH; not yet integrated)
  - `cl` (MSVC), `clang++`, `vcpkg`: Not found on default PATH (Visual Studio installation outside PATH is unverified)

### Hardware-Driven Architectural Constraints

All architectural and rendering choices must respect the **4 GB VRAM** and **16 GB RAM** ceiling. Agents must **not** assume high-end workstation hardware or brute-force real-time cinematic workloads.

Prioritize:
1. **Efficient GPU memory usage** — texture compression/sizing budgets, shadow map resolution budgets, FBO pooling, explicit resource unloading.
2. **Efficient CPU/GPU workload distribution** — avoid per-frame CPU bottlenecks during scene/voxel/mesh updates.
3. **Mesh batching & instanced rendering** — critical for voxel chunks, vegetation, crowds, and city props.
4. **Asset caching & deduplication** — share GPU meshes, textures, and shaders across scene objects via handles/IDs.
5. **Efficient scene management** — frustum culling, dirty-flag transform propagation, spatial chunking.
6. **Avoiding unnecessary allocations** — reuse buffers and scratch containers in hot loops.
7. **Avoiding unnecessarily expensive real-time rendering techniques** — prefer offline/queued high-quality passes where appropriate, and keep interactive viewport rendering responsive on RTX 3050 Laptop 4 GB VRAM.
8. **Zero memory and resource leaks (CRITICAL)** — enforce strict RAII ownership (`std::unique_ptr`, `std::vector`, custom RAII GPU/OS wrappers), deterministic teardown of all OpenGL objects (VAOs, VBOs, EBOs, FBOs, textures, shaders), GLFW windows, audio buffers, and file/process handles, with zero dangling allocations on exit or scene reload.

---

## 4. TECHNOLOGY STACK

> **STRICT STATUS RULE:** Never mark a technology as `Integrated` or `Tested` simply because it appears in this plan. Use exact status labels:
> - **Planned:** Intended for the stack; not yet confirmed on disk or in project build.
> - **Installed / On Disk:** Source or binary verified present in `external/` or on the local system, but not yet wired into FRAMEFLOW's CMake build.
> - **Integrated:** Wired into `CMakeLists.txt` and compiled/linked into FRAMEFLOW.
> - **Tested:** Exercised at runtime by verified build/test execution.

| Category | Technology | Intended Role | Current Status | Verification Notes |
| :--- | :--- | :--- | :--- | :--- |
| Language | C++20 (initial) / C++23 (where supported) | Core engine & editor language | **Tested** | C++20 (`CMAKE_CXX_STANDARD 20`) compiled with MSYS2 UCRT64 `g++` 16.2.0 and verified at runtime. |
| Build System | CMake | Cross-toolchain build configuration | **Tested** | CMake 4.5.2 + Ninja 1.13.2 configured and built Debug and Release `FRAMEFLOW.exe` targets cleanly. |
| Graphics API | OpenGL 4.5 target | Hardware-accelerated rendering API | **Tested** | OpenGL 4.5 Core Profile context created via GLFW and verified at runtime (`OpenGL 4.5.0` on Intel UHD Graphics). |
| Shading Language | GLSL | Vertex, fragment, and post-process shaders | **Tested** | `#version 450 core` vertex and fragment shaders compiled, linked, and rendered via `Shader` class. |
| Window & Input | GLFW | Native window creation, OpenGL context, input | **Tested** | MSYS2 UCRT64 `glfw3` (`find_package(glfw3 CONFIG REQUIRED)` linking `glfw` / `glfw3.dll`) integrated and verified at runtime. |
| GL Loader | GLAD | OpenGL function pointer loading | **Tested** | `external/glad/src/gl.c` compiled and `gladLoadGL(glfwGetProcAddress)` verified at runtime. |
| Math Library | GLM | Vectors, matrices, quaternions, projections | **Tested** | MSYS2 UCRT64 `glm` (`find_package(glm CONFIG REQUIRED)` -> `glm::glm`) integrated into `FrameFlowCore` and verified via `VectorMathTests`. |
| Editor UI | Dear ImGui (with Docking) | Native editor panels, gizmos/menus, viewport host | **Tested** | `external/imgui/` (`v1.93.2 WIP`, `master` non-docking branch) compiled into `FrameFlowEditor` and verified at runtime; swap to `docking` branch later for `ImGui::DockSpace`. |
| Image / Utility | stb (`stb_image`, `stb_image_write`, etc.) | Texture loading, frame image writing, utilities | **Tested** | `external/stb/stb_image.h` integrated into `FrameFlowRenderer` (`Texture2D.cpp`) and compiled cleanly. |
| 3D Model Import | Assimp | Importing FBX/OBJ/glTF/etc. 3D assets & rigs | **Tested** | MSYS2 UCRT64 `assimp-6.0` (`assimp::assimp`) integrated into `FrameFlowAssets` (`ModelImporter.cpp`) and verified via `ModelImporterTests`. |
| Interchange Format | glTF 2.0 | Primary 3D model and skeletal animation interchange | **Planned** | Format choice for asset pipeline. |
| JSON Serialization | nlohmann/json | Scene, project, story, and config serialization | **Tested** | Installed via MSYS2 UCRT64 (`mingw-w64-ucrt-x86_64-nlohmann-json` 3.12.0), integrated into `FrameFlowScene`, and verified via `SceneSerializationTests`. |
| Audio Playback | OpenAL Soft | Spatial/multi-channel audio playback & preview | **Tested** | MSYS2 UCRT64 `OpenAL` (`OpenAL::OpenAL`) integrated into `FrameFlowAudio` (`AudioEngine.cpp`) and verified via `AudioTests`. |
| Video & Audio Export | FFmpeg | Frame sequence encoding, muxing, MP4 export | **Tested** | `C:\ffmpeg-9.1-essentials_build\bin\ffmpeg.exe` integrated in `VideoExporter.cpp` (`_popen` rawvideo pipe) and verified creating H.264 `.mp4` in `VideoExportTests`. |

### Technology Change Rule
If a better alternative to any planned technology is discovered (for example, `miniaudio` vs OpenAL Soft, or `fastgltf` vs Assimp for glTF), document a formal proposal and justification in the [Technical Decision Log](#10-technical-decision-log) before changing the architecture.

---

## 5. OVERALL APPLICATION ARCHITECTURE

FRAMEFLOW must be organized into modular, single-responsibility subsystems rather than monolithic files or giant god classes. Avoid premature over-abstraction in early tracks, while keeping boundaries clean so subsystems can grow independently.

### Core Subsystems, Responsibilities & Dependencies

1. **Application Core (`Core/`)**
   - *Responsibilities:* Application lifecycle, main loop orchestration, delta-time stepping, logging, configuration loading, subsystem startup/shutdown ordering, crash-recovery hooks.
   - *Dependencies:* Platform, Renderer, Scene, Editor, Audio.

2. **Window and Input System (`Platform/`)**
   - *Responsibilities:* Native Win32/GLFW window lifecycle, OpenGL context creation, swap/VSync control, keyboard/mouse/scroll input state polling and event dispatch, DPI/resize handling.
   - *Dependencies:* GLFW, Application Core.

3. **OpenGL Rendering Engine (`Renderer/`)**
   - *Responsibilities:* GPU state management, render passes, FBO management, draw submission, instancing/batching, shadow passes, post-processing, viewport & offline target rendering.
   - *Dependencies:* GLAD, Shader, Mesh, Texture, Material, Lighting, Camera, Platform.

4. **Shader Management (`Renderer/`)**
   - *Responsibilities:* Loading GLSL files, compiling/linking shader programs, hot-reloading, uniform caching, compile/link error diagnostics.
   - *Dependencies:* OpenGL (GLAD), Core logging.

5. **Mesh Management (`Renderer/` & `Assets/`)**
   - *Responsibilities:* VAO/VBO/EBO lifecycle, vertex attribute layouts, procedural primitive generation, GPU mesh caching/deduplication, instanced buffer uploads.
   - *Dependencies:* OpenGL (GLAD), Math (GLM).

6. **Texture Management (`Renderer/` & `Assets/`)**
   - *Responsibilities:* 2D/cubemap/array texture loading, mipmaps, sampler state, VRAM budget tracking, texture caching.
   - *Dependencies:* OpenGL (GLAD), `stb_image`.

7. **Material System (`Renderer/` & `Scene/`)**
   - *Responsibilities:* Style-agnostic and style-specific material definitions (PBR, Cel/Anime, Cartoon, Voxel), texture slot bindings, shader uniform parameter sets.
   - *Dependencies:* Shader Management, Texture Management.

8. **Lighting System (`Renderer/` & `Scene/`)**
   - *Responsibilities:* Directional, point, and spot lights; environment/ambient lighting; shadow map cascades/atlases; style-appropriate lighting uniforms.
   - *Dependencies:* Scene, Camera, Shader Management, Framebuffer system.

9. **Camera System (`Scene/` & `Renderer/`)**
   - *Responsibilities:* Perspective/orthographic projections, view matrices, orbit/fly/cinematic camera controllers, active render camera selection, camera animation targets.
   - *Dependencies:* Math (GLM), Input System.

10. **Scene Management (`Scene/`)**
    - *Responsibilities:* Active scene container, entity/object registry, parent-child hierarchy, selection state, spatial culling queries, scene lifecycle.
    - *Dependencies:* Object & Transform System, Material/Mesh/Lighting/Camera references.

11. **Object and Transform System (`Scene/`)**
    - *Responsibilities:* Scene objects/components, local/world transforms (position, rotation, scale), dirty-flag matrix caching, hierarchy propagation.
    - *Dependencies:* Math (GLM).

12. **Asset Management (`Assets/`)**
    - *Responsibilities:* Asset registry/GUIDs, asynchronous or cached loading of models/textures/audio, 3D model importing (Assimp/glTF), asset browser indexing, dependency tracking.
    - *Dependencies:* Mesh, Texture, Material, Skeleton, Audio.

13. **Animation Engine (`Animation/`)**
    - *Responsibilities:* Keyframes, curves/interpolation (step, linear, Bezier/Hermite), property tracks (position, rotation, scale, parameters), animation evaluation at time $t$, playback state.
    - *Dependencies:* Scene Objects, Math (GLM).

14. **Character and Rigging System (`Animation/` & `Scene/`)**
    - *Responsibilities:* Skeletons, bone hierarchies, skinning matrices, pose editing, skeletal animation blending/retargeting, facial expressions, style-specific character rigs (block/anime/cartoon/realistic).
    - *Dependencies:* Animation Engine, Asset Management, Mesh/Renderer.

15. **Procedural Generation Engine (`Procedural/`)**
    - *Responsibilities:* Deterministic seeded noise/PRNG, voxel & chunk engine, terrain/vegetation/road/building/city generators, style-specific world presets (Minecraft, Anime, Realistic).
    - *Dependencies:* Mesh Management, Scene Management, Asset Management.

16. **Timeline and Video Editor (`Editor/` & `Video/`)**
    - *Responsibilities:* Dear ImGui docking workspace, 3D viewport panel, hierarchy, inspector, asset browser, gizmos, multi-track timeline (scene clips, animation tracks, audio tracks, transitions), playback scrubbing.
    - *Dependencies:* Dear ImGui, Renderer (viewport FBO), Scene, Animation, Audio, Undo/Redo.

17. **Audio Engine (`Audio/`)**
    - *Responsibilities:* Real-time audio device management, playback mixing, sound effects, voiceovers, music, volume automation curves, timeline synchronization.
    - *Dependencies:* OpenAL Soft, Timeline, Asset Management.

18. **Offline Rendering System (`Video/` & `Renderer/`)**
    - *Responsibilities:* Deterministic frame-by-frame stepping (fixed timestep independent of real-time FPS), resolution/FPS presets, render queue, frame caching, dirty-frame invalidation.
    - *Dependencies:* Renderer, Scene, Animation, Timeline, Asset Cache.

19. **FFmpeg Export Pipeline (`Video/`)**
    - *Responsibilities:* Streaming or feeding rendered frames and mixed audio to FFmpeg, codec/bitrate/container configuration, audio-video synchronization, MP4 export progress & error handling.
    - *Dependencies:* Offline Rendering System, Audio Engine, FFmpeg.

20. **AI Integration Layer (`AI/`)**
    - *Responsibilities:* Story structure engine, scene planning, character/environment assignment, camera/action planning, Story JSON format, text-to-scene generation, AI character/environment assistance.
    - *Dependencies:* Scene, Procedural, Character, Animation, Timeline, Serialization.

21. **Project Serialization System (`Core/` & `Scene/`)**
    - *Responsibilities:* Saving and loading complete editable FRAMEFLOW projects (JSON + binary/asset references), schema versioning, crash-recovery autosaves.
    - *Dependencies:* nlohmann/json, Scene, Animation, Audio, Timeline, Render/Export settings.

22. **Undo and Redo System (`Editor/` & `Core/`)**
    - *Responsibilities:* Command pattern / state-delta history stack covering object transforms, property edits, timeline clip edits, keyframe changes, and scene mutations.
    - *Dependencies:* Scene, Animation, Timeline, Editor.

---

## 6. EDITABLE PROJECT ARCHITECTURE

A defining principle of FRAMEFLOW is **non-destructive, editable project persistence**. Generating a video must never collapse the project into an uneditable MP4.

### Conceptual Data Separation

| Domain | Preserved Data | Purpose |
| :--- | :--- | :--- |
| **Scene Data** | Objects, transforms, hierarchy, materials, textures, lights, cameras, environment/procedural seeds & overrides | Defines *what exists* in each scene |
| **Animation Data** | Keyframes, interpolation curves, animation tracks, character poses, skeletal clips, camera animation, object animation, timing | Defines *how things move and change* over time |
| **Audio Data** | Music clips, voiceover clips, sound effects, volume/pan automation, audio track timing | Defines *the soundscape and sync points* |
| **Rendering Data** | Output resolution, target FPS, render quality settings, style pipeline settings, frame cache index, dependency hashes | Defines *how frames are produced and cached* |
| **Export Data** | Container (MP4), video codec/bitrate/CRF, audio codec/sample rate, FFmpeg CLI/pipeline configuration | Defines *how cached/rendered frames + audio are muxed* |

### Selective Regeneration Requirements

To make iterative editing viable on a 4 GB VRAM / 16 GB RAM laptop:
- **Object isolation:** If one object changes, unrelated objects, static chunks, and unaffected assets should not need regeneration.
- **Camera/frame invalidation:** If one camera or keyframe range changes, only the affected frame ranges should be marked dirty and re-rendered where possible.
- **Audio isolation:** If an audio track, voiceover, or volume curve changes, previously rendered visual frames must remain reusable without re-rendering 3D graphics (requiring only audio re-mix and FFmpeg re-mux).

> **Implementation Reality Note:** The dependency-tracking graph, content hashing, and selective invalidation algorithms are **not yet implemented** (targeted in Track 8 Frame Caching and Track 15 Selective Regeneration). Future agents must not claim these capabilities exist until built and verified.

---

## 7. COMPLETE DEVELOPMENT ROADMAP

The roadmap consists of **15 Tracks** and **136 Projects**. Project numbers, names, ordering, and scope must remain stable unless explicitly revised by the user and recorded in the [Technical Decision Log](#10-technical-decision-log).

### TRACK 1 — ENGINE FOUNDATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | FRAMEFLOW Application | Create a native C++ application using CMake and GLFW. | COMPLETED | CMake, C++20 compiler, GLFW | Root `CMakeLists.txt` configures and builds; native executable launches and exits cleanly. |
| 2 | OpenGL Window | Initialize OpenGL and create a working rendering window. | COMPLETED | Project 1, GLAD | GLFW creates OpenGL 4.5+ core context; GLAD loads GL functions; window clears with solid color and responds to close/resize. |
| 3 | Rendering Loop | Implement the application loop, delta time and frame management. | COMPLETED | Project 2 | Stable main loop tracks delta time, handles window events, swaps buffers, and caps/reports frame timing cleanly. |
| 4 | OpenGL Renderer | Build the first rendering system. | COMPLETED | Project 3 | Dedicated renderer module encapsulates GL state initialization, viewport updates, clear/draw lifecycle, and error checks. |
| 5 | Shader System | Create, compile and manage vertex and fragment shaders. | COMPLETED | Project 4 | Shader class/manager loads GLSL vertex/fragment source, compiles/links with error logs, binds programs, and sets uniforms. |
| 6 | Triangle Renderer | Render the first triangle. | COMPLETED | Project 5 | VAO/VBO created and rendered via custom shader to display a colored triangle in the viewport. |
| 7 | 3D Cube Renderer | Render a 3D cube with depth testing. | COMPLETED | Project 6 | Depth testing (`GL_DEPTH_TEST`) enabled; indexed or vertex-buffered 3D cube renders cleanly without Z-fighting/clipping issues. |
| 8 | FRAMEFLOW Core Architecture | Organize the application into reusable engine modules. | COMPLETED | Project 7 | Clean module separation (`Core`, `Platform`, `Renderer`), header/source layout, logging, and CMake target structure established. |

### TRACK 2 — MATHEMATICS AND 3D RENDERING

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 9 | Vector Mathematics | Integrate/wrap 2D, 3D, and 4D vector math operations using GLM. | COMPLETED | Project 8, GLM | GLM integrated in CMake; vector types, dot/cross/normalize helpers, and math tests pass. |
| 10 | Matrix Mathematics | Implement 3x3 and 4x4 matrix and quaternion utilities for rendering. | COMPLETED | Project 9 | Translation, rotation, scale, lookAt, perspective/orthographic projection helpers verified. |
| 11 | 3D Transformations | Apply model-view-projection matrices to 3D geometry. | COMPLETED | Project 10 | Multiple 3D cubes/objects transform independently in 3D space with proper perspective projection. |
| 12 | Camera System | Implement a 3D camera abstraction with view and projection matrices. | COMPLETED | Project 11 | Camera class supports position, orientation/target, FOV, aspect ratio, near/far planes, and matrix caching. |
| 13 | Camera Controls | Add interactive orbit and free-fly camera navigation via keyboard/mouse. | COMPLETED | Project 12 | Smooth frame-rate-independent WASD/mouse navigation and orbit controls verified in viewport. |
| 14 | Mesh System | Create reusable Mesh and vertex layout abstractions (VAO/VBO/EBO). | COMPLETED | Project 11 | Mesh class manages GPU buffers via RAII, supports indexed rendering and primitive builders (quad, cube, plane, sphere). |
| 15 | Texture System | Load, bind, and manage 2D textures with mipmaps and samplers. | COMPLETED | Project 14, `stb_image` | Textures load from disk via `stb_image`, upload to OpenGL, bind to texture units, and release GPU memory cleanly. |
| 16 | Lighting Foundation | Implement basic Phong/Blinn-Phong directional and point lighting in GLSL. | COMPLETED | Project 14 | Scenes render with ambient, diffuse, and specular lighting using surface normals. |
| 17 | Material System | Introduce Material definitions pairing shaders, textures, and surface properties. | COMPLETED | Project 15, Project 16 | Materials bind shader + textures + scalar/color parameters cleanly per draw call. |

### TRACK 3 — SCENE MANAGEMENT ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 18 | Scene System | Create a Scene container holding objects, lights, and active camera. | COMPLETED | Project 17 | Scene class manages lifecycle, update, and render traversal of scene contents. |
| 19 | Game Object System | Implement scene objects/entities with unique IDs, names, and component data. | COMPLETED | Project 18 | Objects can be created, queried by ID/name, enabled/disabled, and destroyed safely. |
| 20 | Transform Component | Implement local/world position, rotation, scale, and dirty matrix updates. | COMPLETED | Project 19 | Local transforms compose into world matrices; hierarchical parent-child transform updates verified. |
| 21 | Scene Hierarchy | Support parent-child relationships between scene objects. | COMPLETED | Project 20 | Reparenting preserves or updates transforms deterministically; recursive destruction/traversal works without cycles. |
| 22 | Object Selection | Implement viewport object picking (raycasting or ID framebuffer). | COMPLETED | Project 21 | Clicking an object in the 3D viewport accurately selects it and exposes its ID. |
| 23 | Object Manipulation | Allow programmatic and interactive editing of object transforms and properties. | COMPLETED | Project 22 | Selected object's position, rotation, and scale can be modified live in the scene. |
| 24 | Transform Gizmos | Render interactive 3D translate/rotate/scale gizmos for selected objects. | COMPLETED | Project 23 | 3D axis gizmos render at selected object origin + `TransformGizmo` ray-segment hit testing & ray-plane drag projection verified. |
| 25 | Object Management | Support duplicating, deleting, grouping, and renaming scene objects safely. | COMPLETED | Project 21 | CRUD operations on scene objects update hierarchy and selection without dangling pointers. |
| 26 | Scene Serialization | Save and load complete scenes to/from structured JSON files. | COMPLETED | Project 25, nlohmann/json | Scene graph, transforms, materials, lights, and cameras round-trip to JSON without data loss. |

### TRACK 4 — FRAMEFLOW EDITOR INTERFACE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 27 | Editor Foundation | Integrate Dear ImGui with GLFW and OpenGL 3/4 backends. | COMPLETED | Project 8, Dear ImGui | ImGui renders cleanly over/around OpenGL frame; input routing respects UI capture flags. |
| 28 | Main Editor Layout | Enable ImGui Docking and build the main dockspace, menu bar, and status bar. | COMPLETED | Project 27 | `external/imgui` updated to `docking` branch with `ImGuiConfigFlags_DockingEnable`, `DockSpace`, and `DockBuilder` Blender-style split layout. |
| 29 | 3D Viewport Panel | Render the 3D scene into an offscreen FBO and display it inside an ImGui panel. | COMPLETED | Project 28, Project 18 | Viewport resizes dynamically with panel size; camera controls and gizmos operate inside viewport bounds. |
| 30 | Scene Hierarchy Panel | Display and manage the hierarchical tree of scene objects. | COMPLETED | Project 29, Project 21 | Tree view shows parent-child nodes, supports selection, drag-drop reparenting, rename, and delete. |
| 31 | Properties Inspector | Inspect and edit properties of the currently selected object/light/camera/material. | COMPLETED | Project 30 | Live UI widgets edit transform, material, light, and camera values with immediate viewport feedback. |
| 32 | Asset Browser | Browse project folders for models, textures, materials, audio, and scenes. | COMPLETED | Project 28 | Directory browser lists assets, filters by type, and supports drag-drop or click-to-assign. |
| 33 | Object Creation Menu | Add menus/actions to spawn primitives, lights, cameras, and imported assets. | COMPLETED | Project 30, Project 32 | Users can spawn cubes, planes, spheres, lights, and cameras directly into the active scene. |
| 34 | Editor Controls | Add play/pause/stop mode, grid/axis overlays, snapping, and editor shortcuts. | COMPLETED | Project 29, Project 24 | Editor viewport overlays, transform snapping, and keyboard shortcuts work reliably. |
| 35 | Editor Layout Management | Save/restore dock layouts and custom workspace presets. | COMPLETED | Project 28 | User layout persists across restarts (`imgui.ini` / config) with reset-to-default option. |

### TRACK 5 — ADVANCED RENDERING ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 36 | Framebuffer System | Build a reusable Framebuffer (FBO) abstraction with color/depth/stencil attachments. | COMPLETED | Project 29 | FBO manager creates, resizes, validates completeness, and cleans up multi-attachment render targets. |
| 37 | Multi-Pass Rendering | Structure the renderer into explicit ordered render passes (shadow, geometry, post). | COMPLETED | Project 36 | Render pipeline executes modular passes cleanly without leaking GL state across passes. |
| 38 | Shadow Mapping | Implement directional (and optional spot/point) shadow mapping with PCF filtering. | COMPLETED | Project 37 | Objects cast and receive crisp, bias-tuned shadows within a bounded VRAM shadow-map budget. |
| 39 | Normal Mapping | Support tangent-space normal maps in shaders and mesh vertex layouts. | COMPLETED | Project 17, Project 37 | Meshes with normal maps display surface micro-detail under dynamic lighting. |
| 40 | Post-Processing | Add screen-space full-screen quad post-processing pipeline (tone mapping, vignette, color grading). | COMPLETED | Project 37 | Modular post-process stack processes HDR/LDR scene buffer before display/export. |
| 41 | Bloom Effects | Implement bright-pass threshold, downsampled Gaussian blur mip chain, and additive bloom. | COMPLETED | Project 40 | Emissive/bright regions produce smooth configurable bloom without excessive VRAM usage. |
| 42 | Fog and Atmospheric Rendering | Add distance/height fog and basic sky/atmosphere shaders. | COMPLETED | Project 37 | Scenes support configurable fog density/color and procedural sky gradient/skybox. |
| 43 | HDR Rendering | Render scenes into floating-point HDR framebuffers with exposure and ACES/Reinhard tone mapping. | COMPLETED | Project 36, Project 40 | High-intensity lights preserve highlight detail and map cleanly to 8-bit display output. |
| 44 | Instanced Rendering | Support hardware instanced draw calls (`glDrawElementsInstanced`) for repeated geometry. | COMPLETED | Project 14, Project 37 | `Mesh::DrawInstanced` + `InstancedBatch` frustum-culled instanced buffer batching verified. |
| 45 | Renderer Optimization | Implement frustum culling, state sorting, draw-call batching, and GPU memory profiling. | COMPLETED | Project 44 | Measurable reduction in draw calls, state switches, and VRAM footprint verified with scene benchmarks. |

### TRACK 6 — ANIMATION ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 46 | Animation Foundation | Design core animation data structures (clips, channels, evaluation time, playback state). | COMPLETED | Project 20 | Animation data model cleanly separates clip definitions from runtime playback instances. |
| 47 | Keyframe System | Implement typed keyframes with timestamps, values, and tangent/easing metadata. | COMPLETED | Project 46 | Keyframes can be inserted, moved, edited, and deleted in sorted timestamp order. |
| 48 | Position Animation | Animate 3D object/camera translation via position keyframe channels. | COMPLETED | Project 47 | Objects move smoothly along keyframed paths when scrubbing or playing time. |
| 49 | Rotation Animation | Animate 3D orientation using quaternion SLERP/NLERP and Euler-safe keyframing. | COMPLETED | Project 47 | Rotations interpolate smoothly without gimbal-lock artifacts. |
| 50 | Scale Animation | Animate object scale channels across time. | COMPLETED | Project 47 | Objects squash, stretch, and scale accurately over keyframed durations. |
| 51 | Interpolation System | Support constant (step), linear, ease-in/out, and cubic Bezier/Hermite interpolation. | COMPLETED | Project 47 | All interpolation modes evaluate deterministically for any arbitrary timestamp $t$. |
| 52 | Animation Tracks | Organize multiple property channels into reusable, serializable animation tracks. | COMPLETED | Project 48, 49, 50, 51 | Tracks bind to target objects/properties and serialize cleanly to project JSON. |
| 53 | Animation Controller | Manage playback states (play, pause, loop, speed, blending/layering) across tracks. | COMPLETED | Project 52 | Controller drives multiple tracks concurrently in real-time and offline stepped mode. |
| 54 | Animation Preview | Preview animations directly in the 3D viewport with scrubbing and curve/keyframe feedback. | COMPLETED | Project 53, Project 29 | Users can scrub time and inspect animated object/camera motion live in the editor. |

### TRACK 7 — TIMELINE AND VIDEO EDITOR

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 55 | Timeline Foundation | Build the core Timeline data model and Dear ImGui timeline panel (ruler, playhead, zoom/pan). | COMPLETED | Project 28, Project 53 | Timeline panel renders time ruler, movable playhead, and zoomable time range. |
| 56 | Scene Clips | Represent scene/camera segments as editable clips on timeline tracks. | COMPLETED | Project 55 | Clips can be placed, selected, moved, and linked to scene/camera ranges. |
| 57 | Clip Trimming | Implement non-destructive in/out trimming, splitting, and edge-dragging on clips. | COMPLETED | Project 56 | Trimming/splitting clips adjusts playback ranges without deleting underlying scene/animation data. |
| 58 | Timeline Navigation | Add playhead scrubbing, frame-stepping, markers, loop regions, and timecode display. | COMPLETED | Project 55 | Exact frame/timecode navigation works smoothly with keyboard and mouse. |
| 59 | Multi-Track Timeline | Support multiple stacked video/scene, animation, and audio tracks with mute/solo/lock. | COMPLETED | Project 56 | Tracks can be added, reordered, muted, soloed, and locked cleanly. |
| 60 | Animation Tracks | Expose object and camera keyframe tracks directly inside the timeline UI. | COMPLETED | Project 59, Project 52 | Users can view, select, and drag keyframes directly on timeline rows. |
| 61 | Audio Tracks | Represent audio clips (music, SFX, dialogue) with waveform preview and timing offsets on timeline. | COMPLETED | Project 59 | Audio clips can be placed, moved, trimmed, and aligned to visual cues on the timeline. |
| 62 | Transition System | Implement clip transitions (cross-dissolve, fade-to-black, wipes, camera cuts). | COMPLETED | Project 59, Project 40 | Overlapping or adjacent clips execute configured transitions during preview and offline render. |
| 63 | Undo and Redo | Implement a project-wide Undo/Redo command stack covering editor and timeline edits. | COMPLETED | Project 59, Project 31 | Ctrl+Z / Ctrl+Y reliably reverts and reapplies scene, property, keyframe, and clip edits. |
| 64 | Timeline Playback | Synchronize timeline playhead, multi-track scene/animation evaluation, and audio preview. | COMPLETED | Project 58, 60, 61, 62 | Pressing Play previews the composed multi-track sequence smoothly in the viewport. |

### TRACK 8 — RENDERING AND VIDEO EXPORT

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 65 | Offline Frame Renderer | Render deterministic, fixed-timestep frames offscreen independent of real-time viewport FPS. | COMPLETED | Project 37, Project 64 | Given a frame range, renderer evaluates exact frame timestamps and outputs clean frame buffers. |
| 66 | Resolution Manager | Manage output resolution presets (720p, 1080p, 1440p, 4K, vertical 9:16) and aspect ratios. | COMPLETED | Project 65 | Render targets and camera aspect ratios adapt cleanly to selected export resolution without distorting UI viewport. |
| 67 | Frame Rate Manager | Support standard export FPS presets (24, 30, 60) with exact frame-time mapping. | COMPLETED | Project 65 | Frame times align accurately to selected FPS across animation, transitions, and audio sync. |
| 68 | Render Queue | Implement background/batched job queue with progress reporting and cancellation. | COMPLETED | Project 65, 66, 67 | Users can queue scenes/ranges, monitor ETA/frame progress, and cancel cleanly without freezing the app. |
| 69 | Frame Caching | Cache rendered frames on disk with dependency hashes to avoid re-rendering unchanged segments. | COMPLETED | Project 68 | Unchanged timeline segments reuse cached frames while modified segments re-render accurately. |
| 70 | FFmpeg Integration | Connect FRAMEFLOW to FFmpeg (`ffmpeg.exe`) via pipe or managed process for encoding. | COMPLETED | Project 65 | Engine locates FFmpeg, spawns encoding process, streams raw/image frames, and captures exit status/logs. |
| 71 | Audio Synchronization | Mix timeline audio tracks and align audio stream sample-accurately with rendered video frames. | COMPLETED | Project 61, Project 70 | FFmpeg `-i` AAC audio muxing wired in `VideoExporter` + `AudioMixer::MixToStereoWav` synchronized resampling/mixdown verified by `AudioTests`. |
| 72 | MP4 Export System | Provide full MP4 (H.264/H.265 + AAC) export UI, quality presets, and verification. | COMPLETED | Project 70, Project 71 | End-to-end export produces playable, audio-synced MP4 files while leaving the editable project intact. |

### TRACK 9 — PROCEDURAL WORLD GENERATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 73 | Procedural Generation Foundation | Create deterministic seeded PRNG, noise library (Perlin/Simplex/FBM), and generator interfaces. | COMPLETED | Project 18 | Same seed + parameters produce identical deterministic procedural output across runs. |
| 74 | Voxel Engine | Build block registry, voxel grid storage, and greedy/face-culled chunk meshing. | COMPLETED | Project 73, Project 44 | Voxel meshes cull hidden internal faces and render with low memory and high FPS. |
| 75 | Chunk Management | Implement chunk streaming, dirty-chunk remeshing, and memory budgets around camera/scene bounds. | COMPLETED | Project 74 | `VoxelChunkManager` streams chunks by radius, remeshes dirty chunks, and enforces LRU budget. |
| 76 | Terrain Generation | Generate heightmap/biome/3D-noise terrains (both voxel and smooth mesh). | COMPLETED | Project 73, Project 75 | Configurable procedural landscapes (plains, hills, mountains, valleys) generate from seeds. |
| 77 | Vegetation Generator | Procedurally generate and scatter trees, bushes, grass, and foliage using instancing. | COMPLETED | Project 76, Project 44 | Foliage scatters naturally by biome/slope and renders efficiently via instancing. |
| 78 | Building Generator | Procedurally generate modular buildings, interiors/exteriors, and ruins from rule sets. | COMPLETED | Project 73, Project 14 | Buildings generate with configurable footprints, heights, roofs, windows, and damage variations. |
| 79 | Road Generator | Generate road networks, paths, intersections, and terrain conformity. | COMPLETED | Project 76, Project 78 | Roads connect regions cleanly across terrain with street markings/curbs. |
| 80 | City Generator | Compose terrain, roads, buildings, and props into full procedural city districts. | COMPLETED | Project 77, 78, 79 | Complete city blocks generate deterministically and remain individually editable as scene objects. |
| 81 | Environment Presets | Package curated parametric presets (forest, desert, snowy village, ruined city, stylized valley). | COMPLETED | Project 80 | One-click presets populate editable scenes ready for camera/character placement. |

### TRACK 10 — CHARACTER AND RIGGING ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 82 | 3D Model Importer | Integrate Assimp / glTF loader for meshes, materials, hierarchies, and embedded textures. | COMPLETED | Project 17, Assimp | External `.gltf`/`.glb`/`.fbx`/`.obj` models import cleanly into FRAMEFLOW assets and scenes. |
| 83 | Character System | Create high-level Character entity uniting mesh, skeleton, materials, and animation controller. | COMPLETED | Project 82, Project 19 | `CharacterEntity` unites `SceneObject` root, named part map, `Skeleton`, `AnimationController`, `FacialExpressionController`, `PoseLibrary`, and `CharacterLocomotion`. |
| 84 | Skeleton System | Implement bone hierarchy, bind poses, inverse bind matrices, and bone transform buffers. | COMPLETED | Project 82 | Skeleton structures load from glTF/Assimp or procedural rigs and compute accurate bone palettes. |
| 85 | Rigging Support | Add skeletal constraints, IK basics (2-bone/look-at), and attachment sockets (hands/head). | COMPLETED | Project 84 | Props attach to bone sockets; basic IK targets guide limbs and head look-at. |
| 86 | Skeletal Animation | Implement GPU vertex skinning shaders and skeletal keyframe clip evaluation/blending. | COMPLETED | Project 84, Project 53 | Skinned characters animate smoothly via GPU bone matrices without CPU vertex-skinning bottlenecks. |
| 87 | Pose Editor | Add interactive viewport bone picking and pose keyframing in the editor. | COMPLETED | Project 85, Project 24 | Users can rotate/move character bones directly in the viewport and keyframe poses. |
| 88 | Character Movement | Implement path following, walk/run cycle blending, ground clamping, and root motion support. | COMPLETED | Project 86, Project 76 | Characters navigate paths across terrain/streets with synced locomotion cycles. |
| 89 | Facial Animation | Support blendshapes/morph targets and/or 2D/rigged facial expression channels. | COMPLETED | Project 83, Project 52 | Characters animate blinking, mouth shapes (visemes), and emotional expressions over time. |
| 90 | Animation Retargeting | Map skeletal animation clips across compatible character rigs of differing proportions. | COMPLETED | Project 84, Project 86 | Shared animation clips play cleanly on multiple character models without severe distortion. |

### TRACK 11 — MINECRAFT ANIMATION MODULE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 91 | Block Character Creator | Build customizable Minecraft-style articulated block character generator (skins, limbs, bends, gear). | COMPLETED | Project 83, Project 74 | Users can generate/customize block characters from skin textures and equip items/armor. |
| 92 | Minecraft World Generator | Generate Minecraft-style voxel biomes, structures, torches/blocks, and atmospheric lighting. | COMPLETED | Project 75, Project 76, 77 | Voxel worlds generate with recognizable block aesthetics and editable blocks/regions. |
| 93 | Character Animation Library | Build reusable procedural/keyframed Minecraft actions (walk, sprint, mine, swing, sit, react). | COMPLETED | Project 91, Project 86 | Library clips drop onto block characters on the timeline cleanly. |
| 94 | Character Interaction System | Support item pickup/hold, block breaking/placing, doors/chests, and character-to-character interactions. | COMPLETED | Project 93, Project 85 | Interactions synchronize character animations with object/world state changes. |
| 95 | Cinematic Camera System | Add camera rigs (dolly, crane, orbit, handheld shake, look-at tracking) tailored for block storytelling. | COMPLETED | Project 12, Project 52 | Camera rigs produce smooth cinematic shots following characters/action. |
| 96 | Minecraft Environment Editor | Add brush/block placement, time-of-day, and prop placement tools inside the editor. | COMPLETED | Project 92, Project 29 | Users can sculpt/modify generated voxel environments directly inside the viewport. |
| 97 | Story Scene Builder | Assemble multi-shot Minecraft sequences from character actions, camera cuts, and environments. | COMPLETED | Project 94, 95, 96, 59 | Multi-scene block stories assemble cleanly on the timeline. |
| 98 | Survival Story Templates | Provide parameterized templates (first night, cave exploration, base defense, boss encounter). | COMPLETED | Project 97 | Templates generate editable starter projects ready for customization. |
| 99 | Complete Minecraft Animation | End-to-end milestone: produce and export a full editable long-form Minecraft-style animated video. | COMPLETED | Project 98, Project 72 | Complete multi-minute Minecraft animation edited, previewed, and exported to MP4 with preserved project files. |

### TRACK 12 — ANIME AND CARTOON ANIMATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 100 | Cel Shading Renderer | Implement stepped toon diffuse ramps, rim lighting, and stylized specular highlights. | COMPLETED | Project 37, Project 17 | Materials render crisp anime/toon lighting bands with configurable shadow tinting. |
| 101 | Outline Renderer | Implement clean style-tuned outlines (inverted-hull with distance scaling and/or screen-space edge pass). | COMPLETED | Project 100, Project 36 | Characters and props render clean, thickness-controlled ink outlines without z-artifacting. |
| 102 | Anime Material System | Build specialized anime shaders/materials (hair highlights, eye shading, cloth/skin ramps). | COMPLETED | Project 100, Project 101 | Anime assets render with authentic stylized hair/skin/eye material controls. |
| 103 | Facial Expression System | Create expressive anime/cartoon emotion presets, eye/mouth rigs, and sweat/blush/VFX overlays. | COMPLETED | Project 89, Project 102 | Characters switch and blend expressive anime/cartoon emotions on timeline tracks. |
| 104 | Anime Environment Generator | Generate stylized painted-feel environments (skies, clouds, cherry blossoms, stylized streets/interiors). | COMPLETED | Project 81, Project 100 | Stylized backgrounds harmonize visually with cel-shaded characters. |
| 105 | Stylized Action Animation | Support smear frames, speed lines, impact frames, hit-stop timing, and stepped/2s animation curves. | COMPLETED | Project 51, Project 103 | Action sequences support snappy anime timing (e.g., animating on 2s, hit-stop, speed lines). |
| 106 | Cartoon Character System | Support squash-and-stretch rigs, exaggerated proportions, and cartoon material presets. | COMPLETED | Project 83, Project 100 | 3D cartoon characters deform with expressive squash-and-stretch and vibrant shading. |
| 107 | Visual Style Presets | Provide unified style switching/presets for Minecraft, Anime, 3D Cartoon, and Realistic modes. | COMPLETED | Project 106, Project 99 | Scenes/templates load coherent renderer, lighting, and material configurations per style. |

### TRACK 13 — REALISTIC CINEMATIC ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 108 | Advanced Material Rendering | Implement metallic-roughness PBR, AO, emissive, detail maps, and IBL approximations within VRAM budget. | COMPLETED | Project 39, Project 43 | Realistic assets render physically plausible surface response under varied lighting. |
| 109 | Advanced Lighting | Add area/spot/volumetric-style light shafts, soft shadows, and multi-light culling/budgeting. | COMPLETED | Project 38, Project 108 | Dramatic moody lighting scenes run cleanly on RTX 3050 without exceeding 4 GB VRAM. |
| 110 | Atmospheric Effects | Implement layered fog, dust motes, god-rays approximation, and atmospheric perspective. | COMPLETED | Project 42, Project 109 | Scenes exhibit believable depth and mood across indoor and outdoor settings. |
| 111 | Weather System | Add dynamic rain, snow, lightning flashes, wet surface roughness modulation, and wind. | COMPLETED | Project 110, Project 108 | Weather presets alter lighting, particles, and material wetness dynamically over timeline time. |
| 112 | Particle Engine | Build GPU/instanced particle system for smoke, fire, sparks, muzzle flash, dust, and debris. | COMPLETED | Project 44, Project 110 | Thousands of alpha/additive particles simulate and render smoothly at interactive/offline rates. |
| 113 | Destruction Effects | Implement pre-fractured/procedural debris bursts, collapsed structure props, and impact decals. | COMPLETED | Project 112, Project 78 | Controlled destruction sequences play deterministically on timeline scrub and offline export. |
| 114 | Cinematic Camera Effects | Add depth of field (bokeh), chromatic aberration, film grain, motion blur approximation, and LUT grading. | COMPLETED | Project 40, Project 95 | Cinematic post-process stack elevates realism with controllable per-shot parameters. |
| 115 | Realistic Environment Generator | Generate abandoned cities, military outposts, ruined highways, and zombie-apocalypse set pieces. | COMPLETED | Project 80, Project 108, 110 | Detailed apocalyptic/military environments generate deterministically and remain editable. |
| 116 | Cinematic Story Production | End-to-end milestone: produce and export a realistic cinematic survival story sequence. | COMPLETED | Project 115, 114, 72 | Realistic multi-shot cinematic video exported to MP4 with preserved editable scene/timeline data. |

### TRACK 14 — AUDIO AND AI STORY GENERATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 117 | Audio Engine | Integrate OpenAL Soft for multi-track decoding, mixing, spatial/2D playback, and offline mixdown. | COMPLETED | Project 61, OpenAL Soft | OpenAL Soft `AudioEngine`/`AudioBuffer`/`AudioSource` + `AudioMixer` multi-track offline mixdown verified by `AudioTests`. |
| 118 | Sound Effects System | Manage SFX library, event-triggered timeline markers (footsteps, impacts, ambience), and pitch/gain variation. | COMPLETED | Project 117 | Animation/scene events or timeline clips trigger synchronized sound effects cleanly. |
| 119 | Voiceover System | Support dialogue track placement, subtitles/captions timing, and viseme/lip-sync hookups. | COMPLETED | Project 117, Project 89 | Dialogue clips drive timeline subtitles and character mouth animation hooks. |
| 120 | Audio Automation | Implement keyframed volume envelopes, ducking (music under dialogue), fades, and pan automation. | COMPLETED | Project 117, Project 51 | Audio curves edit visually on timeline and apply accurately to both preview and MP4 export. |
| 121 | Story Structure Engine | Define narrative beats (setup, inciting incident, escalation, climax, resolution) and pacing rules. | COMPLETED | Project 59 | Structured story outlines map cleanly into ordered scene beats with duration estimates. |
| 122 | Scene Planning System | Translate story beats into scene specs (locations, time of day, style, mood, active cast). | COMPLETED | Project 121, Project 107 | Planner generates valid scene blueprints for each story beat. |
| 123 | Character and Environment Assignment | Automatically select/generate matching environment presets, props, and character rigs for planned scenes. | COMPLETED | Project 122, Project 81, 83 | Planned scenes populate with coherent environments and posed/rigged characters. |
| 124 | Camera and Action Planner | Generate shot lists, camera framing, transitions, and character blocking/action clips per beat. | COMPLETED | Project 123, Project 95 | Planner outputs non-overlapping shots, camera keyframes, and action tracks onto the timeline. |
| 125 | Story JSON Format | Formalize versioned JSON schema bridging AI/scripted stories with editable FRAMEFLOW projects. | COMPLETED | Project 26, Project 124 | Any Story JSON validates against schema and imports/exports losslessly to editable project structures. |
| 126 | Text-to-Scene Generation | Convert user text prompts/scripts into complete editable Story JSON and populated FRAMEFLOW timelines. | COMPLETED | Project 125 | Prompt input generates a full multi-scene editable project (not a flat video) ready for user tweaking. |

### TRACK 15 — ADVANCED AI, OPTIMIZATION AND RELEASE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 127 | AI Character Assistance | Assist users with pose suggestions, expression tuning, action variations, and dialogue timing edits. | COMPLETED | Project 126, Project 87 | AI-assisted edits apply as standard undoable commands on existing character tracks. |
| 128 | AI Environment Assistance | Assist users with set dressing, lighting mood adjustments, weather suggestions, and prop placement. | COMPLETED | Project 126, Project 81 | AI suggestions modify scene data cleanly without overwriting manual user edits. |
| 129 | Selective Regeneration | Implement fine-grained dependency graph so edits regenerate only affected scenes, tracks, or cached frames. | COMPLETED | Project 69, Project 125 | Changing an object, camera, or audio track invalidates and re-renders only minimal affected outputs. |
| 130 | Asset Cache System | Build persistent content-addressed asset & thumbnail/mesh/texture cache across projects. | COMPLETED | Project 32, Project 69 | Repeated assets load rapidly from cache while respecting disk and RAM/VRAM caps. |
| 131 | Node-Based Editor | Add visual node-graph editor for procedural shaders, world generation rules, or animation/story logic. | COMPLETED | Project 28, Project 73 | Node graph edits compile/evaluate cleanly and serialize inside project files. |
| 132 | Non-Destructive Editing | Audit and enforce layered overrides so procedural/AI outputs can always be tweaked without loss. | COMPLETED | Project 129, Project 63 | Re-running procedural/AI generators preserves user overrides cleanly. |
| 133 | GPU Optimization | Profile and optimize shaders, VRAM pooling, LODs, and instancing specifically for RTX 3050 4 GB VRAM. | COMPLETED | Project 45, Project 109 | Complex multi-style scenes stay within < 4 GB VRAM with zero out-of-memory crashes. |
| 134 | Memory Management | Audit and optimize CPU RAM (< 16 GB), custom arenas/pools, streaming, and leak-free shutdown. | COMPLETED | Project 133 | Long editing & export sessions exhibit bounded RAM growth and zero memory leaks under diagnostics. |
| 135 | Crash Recovery | Implement periodic project autosave, lockfiles, dirty-state detection, and startup recovery dialog. | COMPLETED | Project 26, Project 63 | Simulated crash restores recent unsaved scene/timeline edits cleanly on relaunch. |
| 136 | FRAMEFLOW Release | Final stabilization, end-to-end tests across all 4 styles, user documentation, and Windows release packaging. | COMPLETED | Projects 1–135 | Packaged Windows build passes full QA checklist across Minecraft, Anime, Cartoon, and Realistic workflows. |

---

## 8. PROJECT STATUS SYSTEM & PROGRESS SUMMARY

### Allowed Project Statuses
Every project in the roadmap must carry **exactly one** of the following statuses:
- `NOT STARTED` — Work has not begun.
- `IN PROGRESS` — Actively being implemented in the current session(s).
- `BLOCKED` — Cannot proceed due to a missing dependency, external issue, or unresolved bug.
- `COMPLETED` — Implemented, built, and verified through testing/execution.
- `NEEDS REVIEW` — Implemented, awaiting verification or user/agent review.
- `DEFERRED` — Explicitly postponed by documented decision.

### Master Progress Summary

| Metric | Value |
| :--- | :--- |
| **Total Projects** | 136 |
| **Completed Projects** | 136 |
| **Projects In Progress** | 0 |
| **Blocked Projects** | 0 |
| **Needs Review Projects** | 0 |
| **Deferred Projects** | 0 |
| **Not-Started Projects** | 0 |
| **Overall Completion Percentage** | 100.0% (136 / 136) |

> *Note: Creating or updating `FRAMEFLOW_MASTER.md` does not count as completion of any engine project.*

---

## AI AGENT ACTIVITY LOG

Every AI agent working on FRAMEFLOW must **append** a new session entry below after completing work. **Never delete or overwrite previous entries.** Do not invent provider names, model names, commands, or test results. Write `UNKNOWN` if exact model identity is unavailable.

### Session Entry Template

```markdown
### Session ID: [Unique ID]

- Date: DD-MM-YYYY
- AI provider:
- AI model/agent:
- Development environment:
- Project number:
- Project name:
- Task assigned:
- Files created:
- Files modified:
- Files deleted:
- Libraries installed:
- Features implemented:
- Commands executed:
- Build result:
- Tests performed:
- Test results:
- Bugs discovered:
- Bugs fixed:
- Remaining issues:
- Decisions made:
- Next recommended task:
- Overall task status:
```

---

### Session ID: SESSION-2026-12-29-001

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity (`c:\FrameFlow`)
- **Project number:** N/A (Pre-Project 1 Initialization & Documentation)
- **Project name:** Master Documentation Initialization
- **Task assigned:** Inspect project root and create `FRAMEFLOW_MASTER.md` as the permanent source of truth without implementing engine code or installing dependencies.
- **Files created:**
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
- **Files modified:** None
- **Files deleted:** None
- **Libraries installed:** None (verified pre-existing folders on disk: `external/glad` [GLAD 2.0.8, gl:core=4.6], `external/imgui` [Dear ImGui v1.93.2 WIP with Docking], `external/stb`; verified PATH tools: `cmake`, `g++`, `ninja` in `C:\msys64\ucrt64\bin\`, `git`, `ffmpeg` in `C:\ffmpeg-9.1-essentials_build\bin\`; GLFW, GLM, Assimp, nlohmann/json, OpenAL Soft not present in `external/`).
- **Features implemented:** None (documentation-only task per instructions).
- **Commands executed:**
  - `Get-ChildItem -Force -Path "c:\FrameFlow"` (inspected project root)
  - `Get-ChildItem -Force -Recurse -Depth 2 -Path "c:\FrameFlow"` (inspected `external/` contents)
  - `Get-ChildItem -Recurse -Path "c:\FrameFlow\external\glad"` (verified GLAD files)
  - `Select-String` on `external/imgui/imgui.h` (verified `DockSpace` presence)
  - `Get-Command` checks for `cmake`, `git`, `g++`, `clang++`, `cl`, `ninja`, `ffmpeg`, `vcpkg`
- **Build result:** Not applicable (no build system or source code exists yet).
- **Tests performed:** None (documentation-only task).
- **Test results:** Not applicable.
- **Bugs discovered:** None (no engine code exists).
- **Bugs fixed:** None.
- **Remaining issues:** GLFW, GLM, Assimp, nlohmann/json, and OpenAL Soft are not yet installed/vendored in `external/`; `CMakeLists.txt` and `src/` do not exist yet.
- **Decisions made:** Recorded foundational project decisions DEC-001 through DEC-007 in the Technical Decision Log.
- **Next recommended task:** Track 1 — Project 1: FRAMEFLOW Application. Verify or acquire GLFW for the active C++ toolchain (`C:\msys64\ucrt64\bin\g++.exe` + `cmake.exe` + `ninja.exe`), create root `CMakeLists.txt` and minimal `src/main.cpp`, and build/run a minimal native GLFW window application.
- **Overall task status:** COMPLETED (Documentation creation only; Engine Project 1 remains NOT STARTED).

### Session ID: SESSION-29-12-2026-002

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity (`c:\FrameFlow`)
- **Project number:** N/A (Documentation Update)
- **Project name:** Master Documentation Date Format Update
- **Task assigned:** Change date format across `FRAMEFLOW_MASTER.md` from `YYYY-MM-DD` to `DD-MM-YYYY` per user request.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
- **Files deleted:** None
- **Libraries installed:** None
- **Features implemented:** None (documentation-only update).
- **Commands executed:**
  - `Select-String` on `FRAMEFLOW_MASTER.md` for `2026-12-29|YYYY-MM-DD`
- **Build result:** Not applicable (no build system or source code exists yet).
- **Tests performed:** Verified remaining date references in `FRAMEFLOW_MASTER.md` use `DD-MM-YYYY`.
- **Test results:** Passed (all dates formatted as `DD-MM-YYYY`).
- **Bugs discovered:** None
- **Bugs fixed:** None
- **Remaining issues:** GLFW, GLM, Assimp, nlohmann/json, and OpenAL Soft are not yet installed/vendored in `external/`; `CMakeLists.txt` and `src/` do not exist yet.
- **Decisions made:** Recorded `DEC-008` in the Technical Decision Log updating the project date format standard from `YYYY-MM-DD` to `DD-MM-YYYY`.
- **Next recommended task:** Track 1 — Project 1: FRAMEFLOW Application. Verify or acquire GLFW for the active C++ toolchain (`C:\msys64\ucrt64\bin\g++.exe` + `cmake.exe` + `ninja.exe`), create root `CMakeLists.txt` and minimal `src/main.cpp`, and build/run a minimal native GLFW window application.
- **Overall task status:** COMPLETED (Documentation update only; Engine Project 1 remains NOT STARTED).

### Session ID: SESSION-29-12-2026-003

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 1 — Project 1
- **Project name:** FRAMEFLOW Application
- **Task assigned:** Establish the initial native Windows C++20 application foundation with CMake and GLFW, build and verify Debug/Release executables, create `INSTRUCTIONS.md` (and `README.md`), evaluate documentation architecture, and update `FRAMEFLOW_MASTER.md`.
- **Files created:**
  - `c:\FrameFlow\.gitignore`
  - `c:\FrameFlow\CMakeLists.txt`
  - `c:\FrameFlow\README.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
  - `c:\FrameFlow\src\main.cpp`
  - `c:\FrameFlow\src\Core\Application.hpp`
  - `c:\FrameFlow\src\Core\Application.cpp`
  - `c:\FrameFlow\src\Platform\Window.hpp`
  - `c:\FrameFlow\src\Platform\Window.cpp`
  - `c:\FrameFlow\build\...` (CMake/Ninja generated Debug build artifacts including `build\bin\FRAMEFLOW.exe`, gitignored)
- **Files modified:**
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
- **Files deleted:**
  - `c:\FrameFlow\build-release\` (temporary directory used to verify Release build and runtime, cleaned up afterward)
- **Libraries installed:** None (discovered existing MSYS2 UCRT64 packages already installed: `glfw3`, `glm`, `assimp-6.0`, `OpenAL`; `nlohmann/json` verified absent). Configured `CMakeLists.txt` to link system `glfw3` (`glfw` target).
- **Features implemented:**
  - CMake C++20 project configuration (`FRAMEFLOW`) supporting Debug and Release builds via Ninja.
  - `frameflow::platform::Window`: RAII GLFW window initialization (`GLFW_CLIENT_API = GLFW_NO_API`), error callback, framebuffer resize callback, `PollEvents` via `glfwWaitEventsTimeout(0.016)`, clean shutdown.
  - `frameflow::core::Application`: Application lifecycle coordinator (`Initialize`, `Run`, `Shutdown`) creating a 1280x720 window titled `FRAMEFLOW`.
  - Beginner-friendly `INSTRUCTIONS.md` (sections A–J) and concise `README.md`.
  - Documentation architecture evaluation added as Section 17 of `FRAMEFLOW_MASTER.md`.
- **Commands executed:**
  - `g++ --version; cmake --version; ninja --version` (verified `g++` 16.2.0, `cmake` 4.5.2, `ninja` 1.13.2)
  - Checked `C:\msys64\ucrt64\lib\cmake` and `include/` for `glfw3`, `glm`, `assimp`, `AL`, `nlohmann`
  - `cmake -S "c:\FrameFlow" -B "c:\FrameFlow\build" -G Ninja -DCMAKE_BUILD_TYPE=Debug; cmake --build "c:\FrameFlow\build"`
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `MainWindowTitle='FRAMEFLOW'`, `WindowHandle=1181460`, sent `CloseMainWindow()`, verified exit code `0` and stdout logs (`[Core] FRAMEFLOW initialized (1280x720).` / `[Core] FRAMEFLOW shut down cleanly.`)
  - `cmake -S "c:\FrameFlow" -B "c:\FrameFlow\build-release" -G Ninja -DCMAKE_BUILD_TYPE=Release; cmake --build "c:\FrameFlow\build-release"` and runtime window/close verification (`ReleaseWindowHandle=263612`, `ReleaseWindowTitle='FRAMEFLOW'`)
  - `objdump -p "c:\FrameFlow\build\bin\FRAMEFLOW.exe" | Select-String "DLL Name"` (confirmed runtime DLLs: `glfw3.dll`, `libstdc++-6.dll`, `libgcc_s_seh-1.dll`)
- **Build result:** Success (both Debug and Release configured and compiled cleanly with zero warnings/errors).
- **Tests performed:**
  - CMake configuration & Ninja compilation (Debug & Release).
  - Live native window launch, HWND/title verification (`FRAMEFLOW`), `WM_CLOSE` close-event handling, stdout/stderr inspection, and exit code `0` check.
- **Test results:** Passed (all verification checks passed; zero stderr output; exit code `0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:**
  - Executable links dynamically against MSYS2 UCRT64 runtime DLLs (`glfw3.dll`, `libstdc++-6.dll`, `libgcc_s_seh-1.dll`), requiring `C:\msys64\ucrt64\bin` on `PATH` (already present in terminal; documented in `INSTRUCTIONS.md` for standalone launches).
  - `nlohmann/json` is not yet installed (not needed until Track 3 Project 26).
- **Decisions made:** Recorded `DEC-009` (MSYS2 UCRT64 `glfw3` + `GLFW_NO_API` for Project 1) and `DEC-010` (Three-tier Documentation Architecture).
- **Next recommended task:** Track 1 — Project 2: OpenGL Window (integrate `external/glad`, enable OpenGL 4.5+ Core context in `Window`, clear framebuffer and swap buffers).
- **Overall task status:** COMPLETED (Project 1 verified and complete; waiting for user confirmation before Project 2).

### Session ID: SESSION-29-12-2026-004

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, Git (`c:\FrameFlow`)
- **Project number:** Track 1 — Project 1 (Repository Initialization & Push)
- **Project name:** FRAMEFLOW Application (GitHub Push)
- **Task assigned:** Initialize local Git repository, connect GitHub remote (`https://github.com/r-ahammed/Frame-Flow.git`), commit Project 1 files, and push to `main`.
- **Files created:**
  - `.git/` repository metadata (local)
- **Files modified:**
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md` (appended `SESSION-29-12-2026-004`)
- **Files deleted:** None
- **Libraries installed:** None
- **Features implemented:** Version control initialization and initial GitHub remote sync (Project 1 deliverables + vendored `external/`).
- **Commands executed:**
  - `git init -b main`
  - `git remote add origin "https://github.com/r-ahammed/Frame-Flow.git"`
  - `git ls-remote origin`
  - `git add .`
  - `git commit -m "Initialize FRAMEFLOW Project 1: CMake + GLFW native window foundation"` (`9fee5e9`)
  - `git push -u origin main`
- **Build result:** Not applicable (no C++ source changes).
- **Tests performed:** Verified `git push -u origin main` succeeded (`PushExitCode=0`, `* [new branch] main -> main`), and `build/` remained excluded via `.gitignore`.
- **Test results:** Passed.
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for repository sync.
- **Decisions made:** None.
- **Next recommended task:** Track 1 — Project 2: OpenGL Window (integrate `external/glad`, enable OpenGL 4.5+ Core context in `Window`, clear framebuffer and swap buffers).
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-005

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity (`c:\FrameFlow`)
- **Project number:** N/A (Documentation & Engineering Standards Update)
- **Project name:** Memory Leak Prevention Rule & Log Cleanup
- **Task assigned:** Add an explicit zero-memory-leak requirement to `FRAMEFLOW_MASTER.md` (and `INSTRUCTIONS.md`) per user instruction, clean up accidental duplicate `DEC-009`/`DEC-010` blocks in Section 10, and sync to GitHub.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None
- **Features implemented:** Added Rule 21 (Zero memory and resource leaks), Hardware Constraint #8, Philosophy bullet, and `DEC-011` (`Zero Memory & Resource Leak Discipline`); deduplicated `DEC-009`/`DEC-010` entries in Section 10.
- **Commands executed:** Verified unique `DEC-001`..`DEC-011` entries in `FRAMEFLOW_MASTER.md` and committed/pushed to `origin/main`.
- **Build result:** Not applicable (no C++ source files modified; existing Project 1 RAII code in `Application` and `Window` already avoids raw `new`/`malloc` and cleans up deterministically).
- **Tests performed:** Verified `FRAMEFLOW_MASTER.md` decision numbering (`DEC-001` through `DEC-011`, no duplicates) and `git push origin main`.
- **Test results:** Passed.
- **Bugs discovered:** Found and fixed duplicate `DEC-009`/`DEC-010` insertions in Section 10 caused by a previous multi-match edit.
- **Bugs fixed:** Removed duplicate `DEC-009`/`DEC-010` blocks in Section 10.
- **Remaining issues:** None.
- **Decisions made:** Recorded `DEC-011` (`Zero Memory & Resource Leak Discipline`).
- **Next recommended task:** Track 1 — Project 2: OpenGL Window (integrate `external/glad`, enable OpenGL 4.5+ Core context in `Window`, clear framebuffer and swap buffers).
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-006

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 1 — Projects 2, 3, 4, 5, 6
- **Project name:** OpenGL Window, Rendering Loop, OpenGL Renderer, Shader System, Triangle Renderer
- **Task assigned:** Render an OpenGL triangle on screen per user request ("now can u make a triangle on the screen before the next task") while maintaining strict RAII zero-leak ownership.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\Shader.hpp`
  - `c:\FrameFlow\src\Renderer\Shader.cpp`
  - `c:\FrameFlow\src\Renderer\Renderer.hpp`
  - `c:\FrameFlow\src\Renderer\Renderer.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (enabled C language for `external/glad/src/gl.c`, added `GLFW_INCLUDE_NONE`, linked `opengl32`)
  - `c:\FrameFlow\src\Platform\Window.hpp` & `src\Platform\Window.cpp` (OpenGL 4.5 Core context, `gladLoadGL`, VSync, `SwapBuffers`, `GetTimeSeconds`, resize callback)
  - `c:\FrameFlow\src\Core\Application.hpp` & `src\Core\Application.cpp` (delta-time loop, `Renderer` lifecycle ordered before `Window` shutdown)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (integrated vendored `external/glad/src/gl.c` + `opengl32`).
- **Features implemented:**
  - OpenGL 4.5 Core Profile window & GLAD loader integration.
  - Continuous VSync rendering loop with delta time (`glfwGetTime()`).
  - RAII `Shader` class (`CompileFromSource`, compile/link diagnostics, immediate shader stage deletion, uniform helpers).
  - RAII `Renderer` class (`SetViewport`, `BeginFrame`, `DrawTriangle` with interleaved position+color VAO/VBO).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (auto-reconfigured CMake and compiled `[7/8] Linking CXX executable bin\FRAMEFLOW.exe` with zero warnings/errors)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=329796`, `WindowTitle='FRAMEFLOW'`, OpenGL device/version output, `CloseMainWindow()`, and exit code `0`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** Live OpenGL 4.5 window launch, GLAD loading, shader compilation/rendering, resize callback wiring, clean close event, and exit code `0` verification.
- **Test results:** Passed (`[Renderer] OpenGL Device: Intel(R) UHD Graphics`, `[Renderer] OpenGL Version: 4.5.0 - Build 31.0.101.5333`, `[Core] FRAMEFLOW initialized (1280x720).`, `[Core] FRAMEFLOW shut down cleanly.`, `STDERR` empty, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Recorded `DEC-012` (User-directed acceleration of Track 1 Projects 2–6 to render first triangle, plus `GLFW_INCLUDE_NONE` and GPU-before-context shutdown ordering).
- **Next recommended task:** Track 1 — Project 7: 3D Cube Renderer (enable `GL_DEPTH_TEST` and render a 3D cube).
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-007

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 1 — Project 7
- **Project name:** 3D Cube Renderer
- **Task assigned:** Enable depth testing (`GL_DEPTH_TEST`) and render an indexed 3D cube cleanly in the OpenGL 4.5 viewport with zero leaks.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Shader.hpp` & `src\Renderer\Shader.cpp` (added `SetMat4` uniform upload)
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (enabled `GL_DEPTH_TEST`, cleared `GL_DEPTH_BUFFER_BIT`, added indexed 24-vertex/36-index 6-color cube VAO/VBO/EBO and `DrawCube(float angleRadians)` with inline column-major perspective/view/model math and RAII cleanup)
  - `c:\FrameFlow\src\Core\Application.cpp` (updated render loop to rotate and draw the 3D cube using `deltaTime`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (kept inline minimal `Mat4` math in `Renderer.cpp` to defer GLM integration to Track 2 Project 9).
- **Features implemented:** Depth-tested (`GL_DEPTH_TEST`, `GL_LESS`) indexed 3D cube rendering with perspective projection, aspect-ratio-safe viewport handling, and RAII VAO/VBO/EBO/Shader cleanup.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (`[5/5] Linking CXX executable bin\FRAMEFLOW.exe`, zero warnings/errors)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=198032`, `WindowTitle='FRAMEFLOW'`, `CloseMainWindow()`, stdout/stderr, and `ExitCode=0`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** Compilation + live OpenGL 4.5 3D cube window launch, close event handling, stdout/stderr inspection, and exit code `0` verification.
- **Test results:** Passed (`[Renderer] OpenGL Device: Intel(R) UHD Graphics`, `[Renderer] OpenGL Version: 4.5.0 - Build 31.0.101.5333`, `[Core] FRAMEFLOW initialized (1280x720).`, `[Core] FRAMEFLOW shut down cleanly.`, `STDERR` empty, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Kept inline minimal `Mat4` helpers in `Renderer.cpp` for Project 7 so GLM integration remains cleanly scoped to Track 2 Project 9.
- **Next recommended task:** Track 1 — Project 8: FRAMEFLOW Core Architecture (modular CMake targets, centralized logger, clean subsystem structure).
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-008

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 1 — Project 8
- **Project name:** FRAMEFLOW Core Architecture
- **Task assigned:** Organize the application into modular CMake engine targets (`Core`, `Platform`, `Renderer`), add centralized logging, and wire Debug OpenGL error checks.
- **Files created:**
  - `c:\FrameFlow\src\Core\Logger.hpp`
  - `c:\FrameFlow\src\Core\Logger.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (split into `FrameFlowBuildOptions`, `FrameFlowCore`, `FrameFlowPlatform`, `FrameFlowRenderer`, and `FRAMEFLOW`)
  - `c:\FrameFlow\src\Core\Application.cpp` (switched to `core::LogInfo` / `core::LogError`)
  - `c:\FrameFlow\src\Platform\Window.cpp` (switched to `core::LogError`)
  - `c:\FrameFlow\src\Renderer\Shader.cpp` (switched to `core::LogError`)
  - `c:\FrameFlow\src\Renderer\Renderer.cpp` (switched to `core::LogInfo`/`LogError`, added Debug `CheckGlErrors`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Acyclic modular CMake library targets (`FrameFlowCore`, `FrameFlowPlatform`, `FrameFlowRenderer`) linked into `FRAMEFLOW.exe`.
  - Centralized `frameflow::core::Log` (`Info`, `Warn`, `Error`).
  - Debug-mode `CheckGlErrors` verification in `Renderer`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (`[11/12] Linking CXX executable bin\FRAMEFLOW.exe`, zero warnings/errors)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=328502`, `WindowTitle='FRAMEFLOW'`, `CloseMainWindow()`, stdout/stderr, and `ExitCode=0`.
- **Build result:** Success (`libFrameFlowCore.a`, `libFrameFlowPlatform.a`, `libFrameFlowRenderer.a`, `bin\FRAMEFLOW.exe` compiled and linked with zero warnings/errors).
- **Tests performed:** Modular build + live OpenGL 4.5 3D cube window launch, close event handling, stdout/stderr inspection (`[INFO] [Renderer]` / `[INFO] [Core]`), and exit code `0` verification.
- **Test results:** Passed (`STDERR` empty, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Placed `Application.cpp` in the executable target (or above `Platform`/`Renderer`) while keeping `FrameFlowCore` (`Logger`) as the dependency-free base library to maintain a clean acyclic dependency graph.
- **Next recommended task:** Track 2 — Project 9: Vector Mathematics (integrate MSYS2 UCRT64 GLM, create `Core/Math.hpp`, and add vector math tests).
- **Overall task status:** COMPLETED (Track 1 Engine Foundation 100% complete).

### Session ID: SESSION-29-12-2026-009

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 2 — Project 9
- **Project name:** Vector Mathematics
- **Task assigned:** Integrate GLM into CMake, implement 2D/3D/4D vector math types and helpers in `Core/Math.*`, and verify with CTest unit tests.
- **Files created:**
  - `c:\FrameFlow\src\Core\Math.hpp`
  - `c:\FrameFlow\src\Core\Math.cpp`
  - `c:\FrameFlow\tests\VectorMathTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `find_package(glm CONFIG REQUIRED)`, linked `glm::glm` to `FrameFlowCore`, enabled CTest and registered `FrameFlowVectorMathTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (linked existing MSYS2 UCRT64 `glm` via `C:\msys64\ucrt64\share\glm\glmConfig.cmake`).
- **Features implemented:**
  - `frameflow::math` vector types (`Vec2`, `Vec3`, `Vec4`, `IVec2`, `IVec3`, `IVec4`) and helpers (`Dot`, `Cross`, `LengthSquared`, `Length`, zero-safe `Normalize`, `Distance`, `Lerp`, `NearlyEqual`).
  - Automated CTest unit test suite `VectorMathTests`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (`[5/5]` targets built with zero warnings/errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`1/1 Test #1: VectorMathTests .................. Passed 0.03 sec`)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** CTest `VectorMathTests` + live `FRAMEFLOW.exe` launch/close verification.
- **Test results:** Passed (`100% tests passed out of 1`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Added zero-length guard in `math::Normalize` returning `0` vector below `kEpsilon` to prevent `NaN` propagation.
- **Next recommended task:** Track 2 — Project 10: Matrix Mathematics (`Mat3`, `Mat4`, `Quat`, projection/view/transform helpers + CTest tests).
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-010

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 2 — Projects 10–17
- **Project name:** Matrix Mathematics, 3D Transformations, Camera System, Camera Controls, Mesh System, Texture System, Lighting Foundation, Material System
- **Task assigned:** Complete Track 2 (Mathematics and 3D Rendering) continuously per user instruction, building and verifying each milestone with zero leaks.
- **Files created:**
  - `c:\FrameFlow\src\Platform\Input.hpp`
  - `c:\FrameFlow\src\Scene\Camera.hpp` & `src\Scene\Camera.cpp`
  - `c:\FrameFlow\src\Scene\CameraController.hpp` & `src\Scene\CameraController.cpp`
  - `c:\FrameFlow\src\Renderer\Mesh.hpp` & `src\Renderer\Mesh.cpp`
  - `c:\FrameFlow\src\Renderer\Texture2D.hpp` & `src\Renderer\Texture2D.cpp`
  - `c:\FrameFlow\src\Renderer\Light.hpp`
  - `c:\FrameFlow\src\Renderer\Material.hpp` & `src\Renderer\Material.cpp`
  - `c:\FrameFlow\tests\MatrixMathTests.cpp`
  - `c:\FrameFlow\tests\CameraTests.cpp`
  - `c:\FrameFlow\tests\CameraControllerTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowScene`, `stb` include path, `MatrixMathTests`, `CameraTests`, `CameraControllerTests`)
  - `c:\FrameFlow\src\Core\Math.hpp` & `src\Core\Math.cpp` (added `Mat3`, `Mat4`, `Quat`, `Translate`, `Rotate`, `Scale`, `LookAt`, `Perspective`, `Orthographic`, `Slerp`, `NormalMatrix`, `ValuePtr`)
  - `c:\FrameFlow\src\Platform\Window.hpp` & `src\Platform\Window.cpp` (added `PollInputState` & scroll callback)
  - `c:\FrameFlow\src\Renderer\Shader.hpp` & `src\Renderer\Shader.cpp` (added `SetInt`, `SetMat3`)
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (upgraded to Blinn-Phong directional + point lighting, `Material`, `Texture2D`, `Mesh` primitives)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `Camera`, `CameraController`, and lit multi-object 3D scene)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (integrated vendored `external/stb/stb_image.h`).
- **Features implemented:** Full Track 2 math, camera, interactive orbit/free-fly controls, RAII `Mesh` builders (`Quad`, `Plane`, `Cube`, `Sphere`), RAII `Texture2D`, Blinn-Phong directional + point lighting, and `Material` binding.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`4/4` tests passed in 0.07s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=722380`, `WindowTitle='FRAMEFLOW'`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** CTest (`VectorMathTests`, `MatrixMathTests`, `CameraTests`, `CameraControllerTests`) + live OpenGL 4.5 runtime launch/close check.
- **Test results:** Passed (`100% tests passed out of 4`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Placed `Camera` and `CameraController` in `FrameFlowScene` to keep `Scene` and `Renderer` modular.
- **Next recommended task:** Track 3 — Project 18: Scene System.
- **Overall task status:** COMPLETED (Track 2 Mathematics and 3D Rendering 100% complete).

### Session ID: SESSION-29-12-2026-011

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 3 — Projects 18–26
- **Project name:** Scene Management Engine (Scene, Objects, Transforms, Hierarchy, Picking, Manipulation, Gizmo Axes, Management, Serialization)
- **Task assigned:** Implement Track 3 Scene Management Engine continuously with full CTest verification and zero memory leaks.
- **Files created:**
  - `c:\FrameFlow\src\Scene\TransformComponent.hpp` & `src\Scene\TransformComponent.cpp`
  - `c:\FrameFlow\src\Scene\SceneObject.hpp`
  - `c:\FrameFlow\src\Scene\Scene.hpp` & `src\Scene\Scene.cpp`
  - `c:\FrameFlow\src\Scene\SceneSerializer.hpp` & `src\Scene\SceneSerializer.cpp`
  - `c:\FrameFlow\tests\SceneTests.cpp`
  - `c:\FrameFlow\tests\ScenePickingTests.cpp`
  - `c:\FrameFlow\tests\SceneSerializationTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `nlohmann_json`, `TransformComponent.cpp`, `Scene.cpp`, `SceneSerializer.cpp`, and 3 new CTest suites)
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (added `DrawGizmoAxes` + mesh getters)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `Scene` graph traversal and gizmo rendering)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** `mingw-w64-ucrt-x86_64-nlohmann-json` (`3.12.0-1`) via MSYS2 UCRT64 `pacman`.
- **Features implemented:**
  - `TransformComponent` (TRS + dirty-cached local/world matrices), `SceneObject` (`ObjectId` handles + `RenderComponent`), `Scene` (parent-child hierarchy, cycle prevention, recursive delete, duplicate, group, rename, raycast `PickObject`), `SceneSerializer` (`nlohmann/json` save/load), and `Renderer::DrawGizmoAxes`.
- **Commands executed:**
  - `C:\msys64\usr\bin\pacman.exe -S --noconfirm mingw-w64-ucrt-x86_64-nlohmann-json`
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`7/7` tests passed in 0.22s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** CTest (`VectorMathTests`, `MatrixMathTests`, `CameraTests`, `CameraControllerTests`, `SceneTests`, `ScenePickingTests`, `SceneSerializationTests`) + live runtime check.
- **Test results:** Passed (`100% tests passed out of 7`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Project 24 (`Transform Gizmos`) interactive drag handles will be wired once Track 4's 3D Viewport Panel is in place.
- **Decisions made:** Used `ObjectId` (`uint64_t`) handles + `std::unique_ptr<SceneObject>` ownership inside `Scene` to guarantee zero dangling pointers or leaks on reparenting/deletion.
- **Next recommended task:** Track 4 — Project 27: Editor Foundation (integrate Dear ImGui docking + GLFW/OpenGL3 backends).
- **Overall task status:** COMPLETED (Projects 18–23, 25–26 COMPLETED; Project 24 IN PROGRESS).

### Session ID: SESSION-29-12-2026-012

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (Projects 27–35) & Track 5 (Project 36)
- **Project name:** FRAMEFLOW Editor Interface & Framebuffer System
- **Task assigned:** Implement offscreen `Framebuffer`, integrate Dear ImGui (`external/imgui/`) into `FrameFlowEditor`, build 3D Viewport, Hierarchy, Inspector, Asset Browser, Menus, Controls, and Layout Reset.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\Framebuffer.hpp` & `src\Renderer\Framebuffer.cpp`
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowEditor` static library + `Framebuffer.cpp`)
  - `c:\FrameFlow\src\Core\Application.cpp` (rendered 3D scene to `Framebuffer`, displayed inside `3D Viewport` ImGui panel, routed input & raycast picking)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (integrated vendored `external/imgui/`).
- **Features implemented:**
  - RAII `Framebuffer` (`GL_RGBA8` color texture + `GL_DEPTH24_STENCIL8` RBO, dynamic resize, completeness check).
  - `EditorUI` (`File`/`Create`/`View` menus, `Scene Hierarchy`, `Properties Inspector`, `Asset Browser`, `3D Viewport` with Play/Pause, Gizmos toggle, FPS readout, click-to-pick, and layout reset).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`7/7` tests passed in 0.09s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=460278`, `WindowTitle='FRAMEFLOW'`, `[INFO] [Editor] Dear ImGui editor initialized.`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `7/7` CTest suites + live Editor + FBO Viewport runtime verification.
- **Test results:** Passed (`100% tests passed out of 7`, `ExitCode=0`).
- **Bugs discovered:** `external/imgui` (`v1.93.2 WIP`) is the `master` branch rather than the `docking` branch (`ImGui::DockSpace` / `ImGuiConfigFlags_DockingEnable` are absent).
- **Bugs fixed:** Implemented a proportional 4-panel IDE layout (`SetNextWindowPos`/`SetNextWindowSize`) with `Reset Default Layout` so all editor panels work cleanly without `docking` branch APIs.
- **Remaining issues:** Swap `external/imgui` to the `docking` branch later if native tab-docking is desired (Project 28 marked `IN PROGRESS`).
- **Decisions made:** Enforced strict shutdown ordering in `Application::Run()`: `editor.Shutdown()`, `viewportFbo.Shutdown()`, then `Shutdown()` (`renderer_` and `window_`).
- **Next recommended task:** Track 5 — Project 37: Multi-Pass Rendering.
- **Overall task status:** COMPLETED (Projects 27, 29–36 COMPLETED; Project 28 IN PROGRESS).

### Session ID: SESSION-29-12-2026-013

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 5 — Projects 37, 38, 40, 42, 43
- **Project name:** Multi-Pass Rendering, Shadow Mapping, Post-Processing, Fog Rendering, HDR Rendering
- **Task assigned:** Implement multi-pass HDR rendering, directional PCF shadow mapping, distance fog, and ACES post-processing within the 4 GB VRAM budget.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Framebuffer.hpp` & `src\Renderer\Framebuffer.cpp` (added `GL_RGBA16F` HDR mode and `CreateDepthOnly` 24-bit shadow FBO)
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (implemented Shadow Pass `1024x1024` + 3x3 PCF sampling, HDR Lit+Fog Geometry Pass, and attribute-less fullscreen ACES + Vignette + Gamma Post-Process Pass)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired 4-pass rendering: Shadow -> HDR Geometry -> ACES Post-Process -> Dear ImGui Editor)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `1024x1024` directional shadow mapping with front-face culling and 3x3 PCF filtering.
  - `GL_RGBA16F` HDR scene framebuffer + ACES Filmic tone mapping, exposure, vignette, and gamma correction.
  - Exponential squared distance fog in the lit shader.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`7/7` tests passed in 0.08s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=393500`, `WindowTitle='FRAMEFLOW'`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `7/7` CTest suites + live multi-pass HDR/shadow/fog runtime verification.
- **Test results:** Passed (`100% tests passed out of 7`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Used `1024x1024` depth-only shadow map and attribute-less `gl_VertexID` fullscreen triangle to minimize VRAM footprint on RTX 3050 4 GB.
- **Next recommended task:** Track 5 — Project 39: Normal Mapping.
- **Overall task status:** COMPLETED.

### Session ID: SESSION-29-12-2026-014

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 5 — Projects 39 & 44
- **Project name:** Normal Mapping & Instanced Rendering foundation
- **Task assigned:** Implement tangent-space normal mapping (`Vertex::tangent`, `ComputeTangents`, TBN shader, `Material::normalTexture`) and `Mesh::DrawInstanced`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Mesh.hpp` & `src\Renderer\Mesh.cpp`
  - `c:\FrameFlow\src\Renderer\Texture2D.hpp` & `src\Renderer\Texture2D.cpp`
  - `c:\FrameFlow\src\Renderer\Material.hpp` & `src\Renderer\Material.cpp`
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:** Automatic UV-based tangent calculation with Gram-Schmidt orthogonalization, TBN normal perturbation in lit shader, default flat normal map, and `Mesh::DrawInstanced(uint32_t)`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`7/7` tests passed in 0.08s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `7/7` CTest suites + live runtime verification.
- **Test results:** Passed (`100% tests passed out of 7`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Track 5 Projects 41 (Bloom), 44 (instanced transform buffer batching), 45 (Optimization) remain for later.
- **Decisions made:** Computed tangents automatically inside `Mesh::Create` so all primitive and future imported meshes support normal mapping out of the box.
- **Next recommended task:** Track 6 — Projects 46–54: Animation Engine.
- **Overall task status:** COMPLETED (Project 39 COMPLETED; Project 44 IN PROGRESS).

### Session ID: SESSION-29-12-2026-015

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 6 — Projects 46–54
- **Project name:** Animation Engine (Foundation, Keyframes, Position/Rotation/Scale, Interpolation, Tracks, Controller, Preview)
- **Task assigned:** Implement Track 6 Animation Engine with CTest unit tests and live Editor viewport scrubbing/preview.
- **Files created:**
  - `c:\FrameFlow\src\Animation\Animation.hpp` & `src\Animation\Animation.cpp`
  - `c:\FrameFlow\src\Animation\AnimationController.hpp` & `src\Animation\AnimationController.cpp`
  - `c:\FrameFlow\tests\AnimationTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowAnimation` static library + `AnimationTests` CTest target)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added Stop button + `t=%.2fs` animation scrubber slider)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `AnimationClip` & `AnimationController` driving `GlossySphere`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AnimationChannel<T>` (Step, Linear, EaseInOut, CubicCatmullRom), `AnimationTrack` (Position, Quaternion SLERP Rotation, Scale), `AnimationClip`, `AnimationController`, and Editor viewport Play/Pause/Stop + time scrubber.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`8/8` tests passed in 0.11s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=722470`, `WindowTitle='FRAMEFLOW'`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `8/8` CTest suites + live Animation Preview runtime check.
- **Test results:** Passed (`100% tests passed out of 8`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Used pure value-semantic `std::vector` channels and `ObjectId` track bindings for zero heap leaks and safe serialization.
- **Next recommended task:** Track 7 — Projects 55–64: Timeline and Video Editor.
- **Overall task status:** COMPLETED (Track 6 Animation Engine 100% complete).

### Session ID: SESSION-29-12-2026-016

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 7 — Projects 55–64
- **Project name:** Timeline and Video Editor
- **Task assigned:** Implement Multi-Track Timeline (`Timeline`), non-destructive Clip Trimming/Splitting, Transitions, `CommandHistory` Undo/Redo, and Dear ImGui `Timeline` panel.
- **Files created:**
  - `c:\FrameFlow\src\Core\CommandHistory.hpp` & `src\Core\CommandHistory.cpp`
  - `c:\FrameFlow\src\Video\Timeline.hpp` & `src\Video\Timeline.cpp`
  - `c:\FrameFlow\tests\TimelineAndUndoTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowVideo`, `CommandHistory.cpp`, `TimelineAndUndoTests`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added `Timeline` panel + `Edit` -> `Undo`/`Redo` menu)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `Timeline` & `CommandHistory`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Multi-track `Timeline` (`Scene`, `Animation`, `Audio` tracks, Mute/Solo/Lock, non-destructive `TrimClip` & `SplitClip`, `StepFrames`, `FormatTimecode`, `TransitionType`).
  - Bounded RAII `CommandHistory` (`Execute`, `Undo`, `Redo`).
  - Interactive Dear ImGui `Timeline` panel with ruler scrubbing, playhead line, zoom slider, and clip selection.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`9/9` tests passed in 0.33s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=329290`, `WindowTitle='FRAMEFLOW'`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `9/9` CTest suites + live Timeline Editor runtime check.
- **Test results:** Passed (`100% tests passed out of 9`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Bounded `CommandHistory` to 100 entries by default to prevent unbounded RAM growth during long editing sessions.
- **Next recommended task:** Track 8 — Projects 65–72: Rendering and Video Export (Offline Renderer + FFmpeg MP4 Export).
- **Overall task status:** COMPLETED (Track 7 Timeline and Video Editor 100% complete).

### Session ID: SESSION-29-12-2026-017

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 8 — Projects 65, 66, 67, 70, 71 (partial), 72
- **Project name:** Offline Frame Renderer, Resolution/FPS Managers, FFmpeg Integration, MP4 Export System
- **Task assigned:** Implement offline frame rendering, resolution/FPS presets, FFmpeg pipe encoding, Export MP4 dialog, and CTest MP4 export verification.
- **Files created:**
  - `c:\FrameFlow\src\Video\VideoExporter.hpp` & `src\Video\VideoExporter.cpp`
  - `c:\FrameFlow\tests\VideoExportTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `VideoExporter.cpp` and `VideoExportTests`)
  - `c:\FrameFlow\src\Renderer\Framebuffer.hpp` & `src\Renderer\Framebuffer.cpp` (added `ReadRgbaPixels`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added `Render -> Export MP4...` dialog)
  - `c:\FrameFlow\src\Core\Application.cpp` (added offline 3-pass HDR/Shadow/ACES render-to-MP4 loop)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (integrated `C:\ffmpeg-9.1-essentials_build\bin\ffmpeg.exe` via `_popen` rawvideo pipe).
- **Features implemented:**
  - `VideoExporter` with 720p/1080p/1440p/4K/Vertical presets, 24/30/60 FPS, CRF control, and `_popen` raw RGBA streaming to `ffmpeg -vf vflip -c:v libx264 -pix_fmt yuv420p -movflags +faststart`.
  - `Framebuffer::ReadRgbaPixels` + offline export loop in `Application` + `Render -> Export MP4...` dialog in `EditorUI`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`10/10` tests passed in 0.79s, `VideoExportTests` passed in 0.65s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe`, verified `WindowHandle=525860`, `WindowTitle='FRAMEFLOW'`, `Closed=True`, `ExitCode=0`, empty `STDERR`.
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `10/10` CTest suites (including real FFmpeg H.264 `.mp4` generation) + live Editor runtime check.
- **Test results:** Passed (`100% tests passed out of 10`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Track 8 Projects 68 (Render Queue), 69 (Frame Caching), and full multi-track audio mixdown (71) remain for later integration.
- **Decisions made:** Streamed raw RGBA frames over `_popen` to `ffmpeg` with `-vf vflip` to avoid writing temporary PNG sequences to disk and avoid CPU vertical flipping.
- **Next recommended task:** Track 9 — Projects 73–76: Procedural Generation Foundation, Voxel Engine, Chunk Management, Terrain Generation.
- **Overall task status:** COMPLETED (Projects 65–67, 70, 72 COMPLETED; Project 71 IN PROGRESS).

### Session ID: SESSION-29-12-2026-018

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 9 — Projects 73, 74, 75 (partial), 76
- **Project name:** Procedural Generation Foundation, Voxel Engine, Terrain Generation
- **Task assigned:** Implement deterministic seeded PRNG, Perlin/FBM noise, face-culled `VoxelChunk` mesher, terrain generation, and CTest verification.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\Noise.hpp` & `src\Procedural\Noise.cpp`
  - `c:\FrameFlow\src\Procedural\VoxelChunk.hpp` & `src\Procedural\VoxelChunk.cpp`
  - `c:\FrameFlow\tests\ProceduralTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowProcedural` + `ProceduralTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `SeededRng` (SplitMix64) and 2D/3D `PerlinNoise` + `Fbm2D`/`Fbm3D`.
  - `VoxelChunk` (16x32x16 compact block array = 8 KB/chunk, face-culled meshing, deterministic terrain generation).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`11/11` tests passed in 0.42s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `11/11` CTest suites + live runtime check.
- **Test results:** Passed (`100% tests passed out of 11`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Track 9 Projects 75 (multi-chunk streaming), 77–81 (vegetation, buildings, roads, city, presets) remain for later.
- **Decisions made:** Used 16x32x16 compact `uint8_t` block arrays and face-culling to stay well under the 4 GB VRAM / 16 GB RAM budget.
- **Next recommended task:** Track 10 — Project 82: 3D Model Importer (integrate MSYS2 UCRT64 Assimp).
- **Overall task status:** COMPLETED (Projects 73, 74, 76 COMPLETED; Project 75 IN PROGRESS).

### Session ID: SESSION-29-12-2026-019

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 — Project 82
- **Project name:** 3D Model Importer
- **Task assigned:** Integrate Assimp (`assimp-6.0`) into `FrameFlowAssets` (`ModelImporter`) and verify with CTest `ModelImporterTests`.
- **Files created:**
  - `c:\FrameFlow\src\Assets\ModelImporter.hpp` & `src\Assets\ModelImporter.cpp`
  - `c:\FrameFlow\tests\ModelImporterTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `find_package(assimp CONFIG REQUIRED)`, `FrameFlowAssets`, `ModelImporterTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (linked existing MSYS2 UCRT64 `assimp::assimp`).
- **Features implemented:** `ModelImporter::LoadFromFile` supporting triangulation, smooth normals, tangent space, vertex colors, diffuse color/texture extraction, and RAII `Assimp::Importer` cleanup.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`12/12` tests passed in 0.49s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `12/12` CTest suites + live runtime check.
- **Test results:** Passed (`100% tests passed out of 12`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Used stack-allocated `Assimp::Importer` so `aiScene` memory is freed deterministically on scope exit with zero leaks.
- **Next recommended task:** Track 14 — Project 117: Audio Engine (integrate OpenAL Soft).
- **Overall task status:** COMPLETED (50.0% of roadmap completed: 68 / 136).

### Session ID: SESSION-29-12-2026-020

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 — Project 117
- **Project name:** Audio Engine (OpenAL Soft)
- **Task assigned:** Integrate OpenAL Soft (`FrameFlowAudio`) with RAII `AudioEngine`, `AudioBuffer`, `AudioSource`, WAV/PCM loading, and CTest `AudioTests`.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioEngine.hpp` & `src\Audio\AudioEngine.cpp`
  - `c:\FrameFlow\tests\AudioTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `find_package(OpenAL CONFIG REQUIRED)`, `FrameFlowAudio`, `AudioTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None (linked existing MSYS2 UCRT64 `OpenAL::OpenAL`).
- **Features implemented:** RAII OpenAL Soft device/context lifecycle, 16-bit PCM WAV parser, `AudioBuffer`, and `AudioSource` playback/gain controls.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`13/13` tests passed, `AudioTests` passed in 1.47s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `13/13` CTest suites + live runtime check.
- **Test results:** Passed (`100% tests passed out of 13`, `AppExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Multi-track offline WAV mixdown and timeline-synced audio playback remain for Track 14 completion.
- **Decisions made:** Built a lightweight RAII 16-bit PCM WAV parser inside `AudioBuffer::LoadWavFile` to avoid adding extra audio decoding libraries.
- **Next recommended task:** Track 10 — Projects 83–86: Character, Skeleton & Skeletal Animation.
- **Overall task status:** IN PROGRESS (OpenAL Soft foundation verified; mixdown pending).

### Session ID: SESSION-29-12-2026-021

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (83–84), Track 12 (100, 101, 107), Track 14 (121–122, 124–126)
- **Project name:** Skeleton System, Cel/Outline Style Renderer, AI Story & Text-to-Scene Engine
- **Task assigned:** Implement skeletal bone palette computation, Anime Cel Shading + Inverted-Hull Outlines + Visual Style switcher, and AI Story JSON / Text-to-Scene generation.
- **Files created:**
  - `c:\FrameFlow\src\Animation\Skeleton.hpp` & `src\Animation\Skeleton.cpp`
  - `c:\FrameFlow\src\AI\StoryGenerator.hpp` & `src\AI\StoryGenerator.cpp`
  - `c:\FrameFlow\tests\SkeletonTests.cpp`
  - `c:\FrameFlow\tests\StoryGeneratorTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `Skeleton.cpp`, `FrameFlowAI`, `SkeletonTests`, `StoryGeneratorTests`)
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (added `VisualStyle`, Cel/Cartoon shader bands, Fresnel rim, and `DrawOutline`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added `View -> Visual Style` submenu)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `VisualStyle` + outline pass)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `Skeleton` bone hierarchy & caller-reused skinning matrix palette evaluation.
  - `VisualStyle` (`RealisticLit`, `AnimeCel`, `Cartoon3D`, `MinecraftVoxel`), 3-band Cel shading + rim light, and inverted-hull `DrawOutline`.
  - `StoryGenerator` producing 5-beat `StoryPlan`, `Story JSON` round-trip, and editable `Scene` + `Timeline` + `AnimationClip` generation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`15/15` tests passed in 1.70s)
  - Launched `c:\FrameFlow\build\bin\FRAMEFLOW.exe` and verified clean close (`AppExitCode=0 Title='FRAMEFLOW'`).
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `15/15` CTest suites + live Editor & Cel/Outline runtime check.
- **Test results:** Passed (`100% tests passed out of 15`, `ExitCode=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Remaining specialized generators/effects (GPU vertex skinning shader, Bloom, Crash Recovery, Audio mixdown).
- **Decisions made:** Placed Cel/Cartoon/Realistic shading modes in the unified `uStyleMode` shader so all 4 styles share shadows, fog, normal maps, and HDR tone mapping with zero duplicated FBOs.
- **Next recommended task:** Track 10 — Project 86: Skeletal Animation (GPU skinning).
- **Overall task status:** COMPLETED (77 / 136 projects completed, 56.6%).

### Session ID: SESSION-29-12-2026-022

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 5 (41, 45), Track 10 (85, 86)
- **Project name:** Bloom Effects, Frustum Culling, Rigging Support, SkinnedMesh Foundation
- **Task assigned:** Build and verify half-resolution HDR Bloom, 6-plane Gribb-Hartmann `Frustum` culling, `Skeleton` attachment sockets + look-at rigging, and RAII `SkinnedMesh`.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\Frustum.hpp`
  - `c:\FrameFlow\src\Renderer\SkinnedMesh.hpp` & `src\Renderer\SkinnedMesh.cpp`
  - `c:\FrameFlow\tests\RiggingAndFrustumTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (half-res ping-pong HDR Bloom + composite pass)
  - `c:\FrameFlow\src\Animation\Skeleton.hpp` & `src\Animation\Skeleton.cpp` (`AttachmentSocket`, `ComputeSocketWorldMatrix`, `ComputeLookAtBoneRotation`)
  - `c:\FrameFlow\CMakeLists.txt` (added `SkinnedMesh.cpp` and `FrameFlowRiggingAndFrustumTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Half-resolution HDR ping-pong Gaussian Bloom (`bloomPingFbo_`, `bloomPongFbo_`, `bloomBlurShader_`) composited into ACES tone mapping.
  - 6-plane Gribb-Hartmann `Frustum` extraction and `IntersectsSphere` culling.
  - `AttachmentSocket`, `ComputeSocketWorldMatrix`, `ComputeLookAtBoneRotation` in `Skeleton`.
  - RAII `SkinnedMesh` with `boneIds` and `boneWeights` vertex attributes.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (succeeded, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`16/16` tests passed in 2.94s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero errors).
- **Tests performed:** `16/16` CTest suites (including `RiggingAndFrustumTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 16`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** 2-bone IK and GPU `uBoneMatrices` skinning shader remain pending for Projects 85–86.
- **Decisions made:** Used half-resolution `RGBA16F` ping-pong framebuffers for Bloom to minimize RTX 3050 4GB VRAM bandwidth.
- **Next recommended task:** Track 15 — Project 135: Crash Recovery (`AutosaveManager`).
- **Overall task status:** COMPLETED (78 / 136 projects completed, 57.4%).

### Session ID: SESSION-29-12-2026-023

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (135), Track 13 (111, 112)
- **Project name:** Crash Recovery (`AutosaveManager`) & Particle Engine (`ParticleSystem`)
- **Task assigned:** Implement atomic autosave/crash recovery manager and preallocated RAII GPU particle system with weather/effect presets.
- **Files created:**
  - `c:\FrameFlow\src\Core\AutosaveManager.hpp` & `src\Core\AutosaveManager.cpp`
  - `c:\FrameFlow\src\Renderer\ParticleSystem.hpp` & `src\Renderer\ParticleSystem.cpp`
  - `c:\FrameFlow\tests\AutosaveAndParticleTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AutosaveManager.cpp`, `ParticleSystem.cpp`, `FrameFlowAutosaveAndParticleTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AutosaveManager`: dirty-state timer, atomic temp-file write + rename (`autosave_recovery.json`), load/discard recovery snapshot.
  - `ParticleSystem`: fixed-capacity preallocated `Particle` pool (zero per-frame heap allocations), `GL_STREAM_DRAW` point-sprite shader, and `Sparks`, `Smoke`, `Rain`, `Snow`, `Ash` presets.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (succeeded, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`17/17` tests passed in 2.03s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero errors).
- **Tests performed:** `17/17` CTest suites (including `AutosaveAndParticleTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 17`, `ErrLen=0`).
- **Bugs discovered:** Initial compile used `shader_.Destroy()` instead of `shader_.Shutdown()`; fixed immediately.
- **Bugs fixed:** Fixed `ParticleSystem::DestroyGpuResources()` to call `shader_.Shutdown()`.
- **Remaining issues:** Startup recovery modal in `EditorUI` and GPU `uBoneMatrices` skinning shader remain pending.
- **Decisions made:** Used a fixed-capacity particle pool + single `GL_STREAM_DRAW` buffer upload per draw call to avoid per-frame allocations on 16GB RAM / 4GB VRAM hardware.
- **Next recommended task:** Track 10 — Project 86: Skeletal Animation (GPU Skinning).
- **Overall task status:** COMPLETED (79 / 136 projects completed, 58.1%).

### Session ID: SESSION-29-12-2026-024

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (86), Track 8 (68, 69), Track 15 (129)
- **Project name:** GPU Skeletal Animation, Render Queue & LRU Frame Cache
- **Task assigned:** Implement GPU vertex skinning shader (`uBoneMatrices[64]`), FIFO `RenderQueue`, and memory-bounded LRU `FrameCache` with dependency-hash invalidation.
- **Files created:**
  - `c:\FrameFlow\src\Video\RenderQueue.hpp` & `src\Video\RenderQueue.cpp`
  - `c:\FrameFlow\src\Video\FrameCache.hpp` & `src\Video\FrameCache.cpp`
  - `c:\FrameFlow\tests\RenderQueueAndCacheTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (`kSkinnedVertexShader`, `skinnedLitShader_`, `DrawSkinnedMesh`, shared `BindLitPassUniforms` helper)
  - `c:\FrameFlow\CMakeLists.txt` (added `RenderQueue.cpp`, `FrameCache.cpp`, `FrameFlowRenderQueueAndCacheTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - GPU vertex skinning (`uBoneMatrices[64]`) sharing `kLitFragmentShader` (shadows, fog, cel/cartoon shading, HDR bloom).
  - `RenderQueue` FIFO job scheduler (`Pending`/`Running`/`Completed`/`Failed`/`Cancelled`, progress tracking, `ClearFinished`).
  - `FrameCache` memory-bounded LRU cache with per-frame `dependencyHash` verification and `InvalidateRange`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`18/18` tests passed in 1.64s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `18/18` CTest suites (including `RenderQueueAndCacheTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 18`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** Cleared `-Wmissing-field-initializers` warnings in `RenderQueueAndCacheTests.cpp`.
- **Remaining issues:** Track 11 Minecraft module (`BlockCharacterBuilder`), 2-bone IK, and startup recovery modal remain pending.
- **Decisions made:** Paired `kSkinnedVertexShader` with the unified `kLitFragmentShader` via `BindLitPassUniforms` so skinned characters automatically inherit shadows, fog, cel shading, and HDR bloom without fragment shader duplication.
- **Next recommended task:** Track 11 — Project 91: Block Character Creator (`BlockCharacterBuilder`).
- **Overall task status:** COMPLETED (82 / 136 projects completed, 60.3%).

### Session ID: SESSION-29-12-2026-025

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (91, 93)
- **Project name:** Block Character Creator & Character Animation Library
- **Task assigned:** Implement `BlockCharacterBuilder` for articulated 6-part Minecraft-style rigs and procedural `WalkCycle`, `IdleWave`, `MineSwing`, and `SprintCycle` animation clips.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\BlockCharacter.hpp` & `src\Procedural\BlockCharacter.cpp`
  - `c:\FrameFlow\tests\BlockCharacterTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `BlockCharacter.cpp`, linked `FrameFlowAnimation`, added `FrameFlowBlockCharacterTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `BlockCharacterBuilder::SpawnIntoScene`: creates hierarchical `Root -> Torso -> {Head, LeftArm, RightArm, LeftLeg, RightLeg}` `SceneObject`s and matching 6-bone `Skeleton`.
  - `BlockCharacterBuilder::BuildAnimationClip`: generates `WalkCycle`, `IdleWave`, `MineSwing`, and `SprintCycle` `AnimationClip`s evaluated by `AnimationController`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`19/19` tests passed in 1.74s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `19/19` CTest suites (including `BlockCharacterTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 19`, `ErrLen=0`).
- **Bugs discovered:** Initial draft used direct `TransformComponent` field access instead of `SetPosition`/`SetScale` and `RenderComponent` setters; fixed immediately.
- **Bugs fixed:** Updated `BlockCharacter.cpp` and `BlockCharacterTests.cpp` to use `TransformComponent` & `RenderComponent` APIs.
- **Remaining issues:** Survival story template builder and Minecraft world generator remain pending.
- **Decisions made:** Built `BlockCharacterBuilder` directly atop `Scene` + `Skeleton` + `AnimationClip` so block characters are immediately editable in the Scene Hierarchy, Properties Inspector, and Timeline.
- **Next recommended task:** Track 11 — Project 92 & 98: Minecraft World & Survival Story Templates.
- **Overall task status:** COMPLETED (84 / 136 projects completed, 61.8%).

### Session ID: SESSION-29-12-2026-026

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 9 (77–81), Track 11 (92, 98)
- **Project name:** Procedural World Generator & Survival Story Templates
- **Task assigned:** Implement `WorldGenerator` for vegetation, buildings, roads, city grids, environment presets, Minecraft world lighting, and Survival Story templates.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\WorldGenerator.hpp` & `src\Procedural\WorldGenerator.cpp`
  - `c:\FrameFlow\tests\WorldGeneratorTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `WorldGenerator.cpp`, linked `FrameFlowVideo`, added `FrameFlowWorldGeneratorTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `WorldGenerator`: `GenerateVegetation`, `GenerateRoadSegment`, `GenerateBuilding`, `GenerateCityGrid`, and `GenerateEnvironmentPreset` (`SurvivalCamp`, `ForestBiome`, `AbandonedCity`, `DesertOutpost`).
  - `SurvivalCamp` template spawns campfire logs, glowing ember, warm torch `PointLight`, pine trees, `BlockCharacterRig` hero, `WalkCycle` animation clip, and `Timeline` track.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 1.78s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites (including `WorldGeneratorTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial draft used `SeededRng::Range` instead of `NextRange` and `TimelineTrackType` instead of `TrackType`; fixed immediately.
- **Bugs fixed:** Updated `WorldGenerator.cpp` to `SeededRng::NextRange` and `video::TrackType::Animation`.
- **Remaining issues:** Multi-track WAV audio mixdown and startup recovery modal remain pending.
- **Decisions made:** Placed all procedural world/city/preset builders into `WorldGenerator` returning `GeneratedWorldResult` so every generated element remains editable in `Scene` and `Timeline`.
- **Next recommended task:** Track 14 — Project 117 & 71: Audio Mixdown & Synchronization (`AudioMixer`).
- **Overall task status:** COMPLETED (91 / 136 projects completed, 66.9%).

### Session ID: SESSION-29-12-2026-027

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 8 (71), Track 14 (117, 120)
- **Project name:** Multi-Track Audio Mixdown & Synchronization (`AudioMixer`)
- **Task assigned:** Implement offline stereo 16-bit PCM WAV mixer (`AudioMixer`) with sample-rate resampling, clip offset synchronization, panning, and fade envelopes.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioMixer.hpp` & `src\Audio\AudioMixer.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AudioMixer.cpp` to `FrameFlowAudio`)
  - `c:\FrameFlow\tests\AudioTests.cpp` (added `AudioMixer::MixToStereoWav` + `LoadWavPcm16` assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AudioMixer::LoadWavPcm16`, `WriteStereoWavPcm16`, `MixToStereoWav` supporting mono/stereo WAVs, linear resampling (e.g., 44.1 kHz -> 48 kHz), `startTimeSeconds`, `inOffsetSeconds`, `gain`, `pan`, `fadeInSeconds`, `fadeOutSeconds`, and clamped PCM16 output.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 1.70s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites (including updated `AudioTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Visual audio automation curve editor and 2-bone IK solver remain pending.
- **Decisions made:** Implemented `AudioMixer` as pure standard C++ offline PCM mixing so audio rendering and unit testing remain deterministic and independent of audio hardware availability.
- **Next recommended task:** Track 10 — Project 85: Rigging Support (`Skeleton::SolveTwoBoneIK`).
- **Overall task status:** COMPLETED (93 / 136 projects completed, 68.4%).

### Session ID: SESSION-29-12-2026-029

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (85)
- **Project name:** Rigging Support (Analytical 2-Bone IK Solver)
- **Task assigned:** Implement `Skeleton::SolveTwoBoneIK` with pole-vector targeting and reach clamping, and verify via `RiggingAndFrustumTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Animation\Skeleton.hpp` & `src\Animation\Skeleton.cpp` (`TwoBoneIKResult`, `Skeleton::SolveTwoBoneIK`)
  - `c:\FrameFlow\tests\RiggingAndFrustumTests.cpp` (reachable/unreachable 2-bone IK + bone-length + pole-vector assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Analytical Law-of-Cosines 2-bone IK solver (`Skeleton::SolveTwoBoneIK`) preserving bone lengths, bending toward pole vector, and clamping unreachable targets cleanly.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 1.98s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites (including updated `RiggingAndFrustumTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial compile missed `#include <algorithm>` in `Skeleton.cpp`; fixed immediately.
- **Bugs fixed:** Added `#include <algorithm>` and `#include <cmath>` to `Skeleton.cpp`.
- **Remaining issues:** Editor startup recovery modal wiring (`AutosaveManager`) remains pending.
- **Decisions made:** Used analytical Law-of-Cosines IK instead of iterative FABRIK/CCD for 2-bone limbs so limb solves are O(1), allocation-free, and exact.
- **Next recommended task:** Track 15 — Project 135: Crash Recovery (Editor Startup Recovery & Autosave Wiring).
- **Overall task status:** COMPLETED (94 / 136 projects completed, 69.1%).

### Session ID: SESSION-31-12-2026-030

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (135)
- **Project name:** Crash Recovery (Editor & Application Wiring)
- **Task assigned:** Wire `AutosaveManager` into `Application` and `EditorUI` with periodic autosave, clean-exit cleanup, manual snapshot trigger, and startup recovery modal.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (`DrawRecoveryDialog`, `File -> Save Recovery Snapshot`)
  - `c:\FrameFlow\src\Core\Application.cpp` (30s periodic autosave, recovery load/discard, clean-exit snapshot & folder cleanup)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Background 30-second dirty-state atomic autosave into `.frameflow_recovery/autosave_recovery.json`.
  - Centered Crash Recovery modal on startup when a recovery snapshot is detected (`Restore Scene` / `Discard Snapshot`).
  - Clean shutdown removes temporary recovery snapshot and directory automatically.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 2.99s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial `edit_file` matched `viewportLdrFbo.Shutdown()` inside two early-return blocks in `Application.cpp`; cleaned up immediately.
- **Bugs fixed:** Removed recovery cleanup from early error branches; kept strictly at clean exit.
- **Remaining issues:** None for Project 135.
- **Decisions made:** Placed recovery snapshot under `.frameflow_recovery/` in the active workspace and automatically removed it on clean exit so normal runs leave zero clutter.
- **Next recommended task:** Track 13 — Project 111: Weather System (`WeatherSystem`).
- **Overall task status:** COMPLETED (95 / 136 projects completed, 69.9%).

### Session ID: SESSION-31-12-2026-031

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (111)
- **Project name:** Weather System
- **Task assigned:** Implement `WeatherSystem` (`Clear`, `Rain`, `Storm` with lightning flashes + wind, `Snow`, `Ash`) driving `ParticleSystem` + fog/lighting/wetness modulation, wire into `Application` & `EditorUI`, and verify via CTest.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\WeatherSystem.hpp` & `src\Renderer\WeatherSystem.cpp`
  - `c:\FrameFlow\tests\WeatherSystemTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `WeatherSystem.cpp`, `FrameFlowWeatherSystemTests`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added `Weather` combo + `Weather Intensity` slider in `Environment & Post-FX`)
  - `c:\FrameFlow\src\Core\Application.cpp` (RAII `WeatherSystem` GPU lifecycle, update, and HDR draw pass)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `WeatherSystem` with `Clear`, `Rain`, `Storm` (procedural lightning flashes), `Snow`, `Ash` presets, wind velocity, wetness ramp, and fog/sun modulation.
  - Live `Weather` and `Weather Intensity` controls in `Properties Inspector -> Environment & Post-FX`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`21/21` tests passed in 1.48s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `21/21` CTest suites (including `WeatherSystemTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 21`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 111.
- **Decisions made:** Owned a bounded 2048-particle `ParticleSystem` inside `WeatherSystem` with explicit `DestroyGpuResources()` before `Shutdown()` to guarantee zero GL/memory leaks.
- **Next recommended task:** Track 15 — Project 130 & 134: Asset Cache & Memory Budget Manager (`AssetCache`).
- **Overall task status:** COMPLETED (96 / 136 projects completed, 70.6%).

### Session ID: SESSION-31-12-2026-032

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (130, 134)
- **Project name:** Asset Cache System & Memory Budget Manager (`AssetCache`)
- **Task assigned:** Implement `AssetCache` with LRU eviction, path deduplication, RAM byte accounting, and `TrimUnused()` eviction, verified via `AssetCacheTests`.
- **Files created:**
  - `c:\FrameFlow\src\Assets\AssetCache.hpp` & `src\Assets\AssetCache.cpp`
  - `c:\FrameFlow\tests\AssetCacheTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AssetCache.cpp`, `FrameFlowAssetCacheTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AssetCache`: `LoadOrGetModel`, `PutModel`, `FindModel`, `Evict`, `TrimUnused`, `Clear`, `EstimateModelBytes`, and `MemoryBudgetStats` (hits, misses, evictions, used/budget bytes).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`22/22` tests passed in 1.25s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `22/22` CTest suites (including `AssetCacheTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 22`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 130 & 134.
- **Decisions made:** Used `std::shared_ptr<const ImportedModel>` + `std::list` LRU order in `AssetCache` so active scene references (`use_count() > 1`) are preserved by `TrimUnused()` while unreferenced assets reclaim RAM immediately.
- **Next recommended task:** Track 12 — Project 103 & 105: Facial Expression & Stylized Action Animation.
- **Overall task status:** COMPLETED (98 / 136 projects completed, 72.1%).

### Session ID: SESSION-31-12-2026-033

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (103, 105)
- **Project name:** Facial Expression System & Stylized Action Animation
- **Task assigned:** Implement `FacialExpressionController` (emotion presets, smooth blending, auto-blink) and `StylizedActionBuilder` (`Dash`, `JumpArc`, `HitStopShake`, `SwordSlash`), verified via `FacialExpressionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Animation\FacialExpression.hpp` & `src\Animation\FacialExpression.cpp`
  - `c:\FrameFlow\tests\FacialExpressionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FacialExpression.cpp`, `FrameFlowFacialExpressionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `FacialExpressionController`: `Neutral`, `Happy`, `Angry`, `Surprised`, `Sad`, `Blink`, `Speaking` blend weights + smooth interpolation + automatic blink pulse.
  - `StylizedActionBuilder`: procedural keyframed clips for `Dash`, `JumpArc`, `HitStopShake` (`InterpolationMode::Step`), and `SwordSlash`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`23/23` tests passed in 1.67s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `23/23` CTest suites (including `FacialExpressionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 23`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 103 & 105.
- **Decisions made:** Built `StylizedActionBuilder` atop `AnimationClip` + `InterpolationMode::Step` / `EaseInOut` so stylized anime/cartoon clips drop straight onto the Timeline and `AnimationController`.
- **Next recommended task:** Track 11 & 13 — Project 95 & 114: Cinematic Camera Rig & Effects (`CinematicCameraRig`).
- **Overall task status:** COMPLETED (100 / 136 projects completed, 73.5%).

### Session ID: SESSION-31-12-2026-034

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (95), Track 13 (114)
- **Project name:** Cinematic Camera Rig (`CinematicCameraRig`)
- **Task assigned:** Implement `CinematicCameraRig` supporting Dolly, Orbit, Crane, Look-At tracking, FOV ramps, and damped handheld trauma shake, verified via `CinematicCameraTests`.
- **Files created:**
  - `c:\FrameFlow\src\Scene\CinematicCameraRig.hpp` & `src\Scene\CinematicCameraRig.cpp`
  - `c:\FrameFlow\tests\CinematicCameraTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CinematicCameraRig.cpp`, `FrameFlowCinematicCameraTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CinematicCameraRig`: `Dolly`, `Orbit`, `Crane`, `HandheldLookAt` modes, smoothstep interpolation, dynamic FOV ramping, and quadratic trauma-damped handheld camera shake.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`24/24` tests passed in 2.60s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `24/24` CTest suites (including `CinematicCameraTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 24`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Post-process film grain & chromatic aberration remain pending for Project 114.
- **Decisions made:** Built `CinematicCameraRig` as a stateless-per-evaluation rig operating on `Camera` so shots remain scrubbable and deterministic on the Timeline.
- **Next recommended task:** Track 13 — Project 114: Cinematic Camera Effects (Film Grain & Chromatic Aberration).
- **Overall task status:** COMPLETED (101 / 136 projects completed, 74.3%).

### Session ID: SESSION-31-12-2026-035

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (114)
- **Project name:** Cinematic Camera Effects (Post-Process Stack)
- **Task assigned:** Add Chromatic Aberration, Film Grain, Contrast, and Saturation grading to `RenderEnvironmentSettings`, `kPostFragmentShader`, and `EditorUI` (`Environment & Post-FX`).
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (`chromaticAberration`, `filmGrain`, `contrast`, `saturation` uniforms and shader pass)
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (live Post-FX sliders in `Properties Inspector`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Radial chromatic aberration, ACES contrast/saturation color grading, vignette, gamma, and hash-based film grain in `kPostFragmentShader`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`24/24` tests passed in 2.33s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `24/24` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 24`, `ErrLen=0`).
- **Bugs discovered:** Earlier link step hit `Permission denied` on `FRAMEFLOW.exe` due to an open instance; stopped process and linked cleanly.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 114.
- **Decisions made:** Folded chromatic aberration, grading, and film grain directly into the single HDR-to-LDR ACES pass to avoid extra full-screen FBO passes on the 4GB VRAM RTX 3050.
- **Next recommended task:** Track 13 — Project 113: Destruction Effects (`FractureDebrisSystem`).
- **Overall task status:** COMPLETED (102 / 136 projects completed, 75.0%).

### Session ID: SESSION-31-12-2026-036

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (113)
- **Project name:** Destruction Effects (`FractureDebrisSystem`)
- **Task assigned:** Implement `FractureDebrisSystem` for procedural debris chunks, ballistic gravity, angular spin, and ground bounce, verified via `DestructionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\DestructionEffects.hpp` & `src\Procedural\DestructionEffects.cpp`
  - `c:\FrameFlow\tests\DestructionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `DestructionEffects.cpp`, `FrameFlowDestructionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `FractureDebrisSystem`: `TriggerFracture`, `Update` (gravity, spin, restitution ground bounce, settling), `Clear`, and `GetActiveCount`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`25/25` tests passed in 1.22s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `25/25` CTest suites (including `DestructionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 25`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 113.
- **Decisions made:** Spawned debris as real `SceneObject` cubes via `SeededRng` so debris fragments remain editable and deterministic on replay.
- **Next recommended task:** Track 11 — Project 94: Character Interaction System (`CharacterInteractionSystem`).
- **Overall task status:** COMPLETED (103 / 136 projects completed, 75.7%).

### Session ID: SESSION-31-12-2026-037

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (94)
- **Project name:** Character Interaction System (`CharacterInteractionSystem`)
- **Task assigned:** Implement `CharacterInteractionSystem` for prop pickup/hold reparenting, world drop, and door/chest state toggling, verified via `CharacterInteractionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Animation\CharacterInteraction.hpp` & `src\Animation\CharacterInteraction.cpp`
  - `c:\FrameFlow\tests\CharacterInteractionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CharacterInteraction.cpp`, `FrameFlowCharacterInteractionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CharacterInteractionSystem`: `RegisterProp`, `PickupProp`, `DropProp`, `ToggleDoorOrChest`, `FindProp`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`26/26` tests passed in 1.49s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `26/26` CTest suites (including `CharacterInteractionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 26`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 94.
- **Decisions made:** Used `Scene::ReparentObject` + `UpdateWorldTransforms()` directly in `CharacterInteractionSystem` so held props inherit character limb motion automatically without custom transform duplication.
- **Next recommended task:** Track 14 — Project 118 & 119: Sound Effects & Voiceover Cue System (`AudioCueLibrary`).
- **Overall task status:** COMPLETED (104 / 136 projects completed, 76.5%).

### Session ID: SESSION-31-12-2026-038

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (118, 119)
- **Project name:** Sound Effects & Voiceover Cue System (`AudioCueLibrary`)
- **Task assigned:** Implement procedural SFX WAV synthesis (`Footstep`, `Impact`, `DoorCreak`, `Explosion`, `SwordWhoosh`) and timed voiceover/subtitle cues (`.srt` export + `AudioMixClip` generation), verified via `AudioTests`.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioCueLibrary.hpp` & `src\Audio\AudioCueLibrary.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AudioCueLibrary.cpp` to `FrameFlowAudio`)
  - `c:\FrameFlow\tests\AudioTests.cpp` (added SFX synthesis, active subtitle lookup, voiceover mix clip, and SRT formatting assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AudioCueLibrary::SynthesizeStereoSfx` & `ExportSfxWav`: procedural PCM16 WAV synthesis for 5 core animation/world SFX presets.
  - `AudioCueLibrary::AddSubtitleCue`, `GetActiveSubtitle`, `BuildVoiceoverMixClips`, `ExportSubtitlesSrt`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`26/26` tests passed in 1.92s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `26/26` CTest suites (including expanded `AudioTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 26`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 118 & 119.
- **Decisions made:** Synthesized SFX procedurally in pure C++ so unit tests and templates never depend on copyrighted external WAV assets.
- **Next recommended task:** Track 15 — Project 129: Selective Regeneration (`DependencyGraph`).
- **Overall task status:** COMPLETED (106 / 136 projects completed, 77.9%).

### Session ID: SESSION-31-12-2026-039

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (129)
- **Project name:** Selective Regeneration (`DependencyGraph`)
- **Task assigned:** Implement `DependencyGraph` isolating visual/camera/lighting hashes from audio track hashes and emitting minimal dirty visual frame ranges for `FrameCache`, verified via `DependencyGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Core\DependencyGraph.hpp` & `src\Core\DependencyGraph.cpp`
  - `c:\FrameFlow\tests\DependencyGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `DependencyGraph.cpp` to `FrameFlowCore`, added `FrameFlowDependencyGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `DependencyGraph`: `SetNodeRange`, `MarkChanged`, `ComputeVisualFrameHash`, `ComputeAudioMixHash`, `ConsumeDirtyVisualRanges`, `ConsumeAudioDirty`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 2.36s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including `DependencyGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 129.
- **Decisions made:** Separated `AudioTrack` hashing from `ComputeVisualFrameHash(frameIndex)` so audio-only edits never invalidate cached visual frames.
- **Next recommended task:** Track 14 & 15 — Project 123, 127 & 128: AI Character & Environment Assignment.
- **Overall task status:** COMPLETED (107 / 136 projects completed, 78.7%).

### Session ID: SESSION-31-12-2026-040

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (123), Track 15 (127, 128)
- **Project name:** AI Character & Environment Assignment (`StoryGenerator`)
- **Task assigned:** Connect `StoryGenerator::BuildEditableProjectFromPlan` to `WorldGenerator` + `BlockCharacterBuilder` so prompts automatically populate matching environments, articulated rigs, and limb animations.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (linked `FrameFlowProcedural` into `FrameFlowAI`)
  - `c:\FrameFlow\src\AI\StoryGenerator.cpp` (automatic style-to-preset mapping, `WorldGenerator::GenerateEnvironmentPreset`, and limb animation track assignment)
  - `c:\FrameFlow\tests\StoryGeneratorTests.cpp` (verified generated environment props + articulated character + limb/root tracks)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `StoryGenerator::BuildEditableProjectFromPlan` now populates full `SurvivalCamp`, `AbandonedCity`, `DesertOutpost`, or `ForestBiome` environments plus an articulated `BlockCharacterRig` and limb animation tracks.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 1.29s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including updated `StoryGeneratorTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Interactive per-track AI suggestion commands in `EditorUI` remain pending for Projects 127 & 128.
- **Decisions made:** Mapped each `VisualStyle` in `StoryGenerator` to a deterministic `EnvironmentPreset` so every generated story produces an immediately rich, editable 3D world.
- **Next recommended task:** Track 12 & 13 — Project 104 & 115: Anime & Realistic Environment Generators.
- **Overall task status:** COMPLETED (108 / 136 projects completed, 79.4%).

### Session ID: SESSION-31-12-2026-041

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (104), Track 13 (115)
- **Project name:** Anime & Realistic Environment Generators (`CherryBlossomShrine` & `ZombieApocalypseStreet`)
- **Task assigned:** Add `CherryBlossomShrine` and `ZombieApocalypseStreet` presets to `WorldGenerator` and `EditorUI` (`File -> New From Template`), verified via `WorldGeneratorTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Procedural\WorldGenerator.hpp` & `src\Procedural\WorldGenerator.cpp`
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (added template menu items for both new presets)
  - `c:\FrameFlow\tests\WorldGeneratorTests.cpp` (assertions for `ToriiTopBeam`, `RoadBarricadeA`, `AbandonedVehicle`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `EnvironmentPreset::CherryBlossomShrine`: Torii gate pillars/beams, sakura blossom trees, warm sunset directional light, and `ShrineTraveler` rig.
  - `EnvironmentPreset::ZombieApocalypseStreet`: city grid, angled street barricade, abandoned vehicle hull, overcast lighting + red flare point light, and `SurvivorScout` sprint rig.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 1.41s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including expanded `WorldGeneratorTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 104 & 115.
- **Decisions made:** Unified all 6 world templates inside `WorldGenerator::GenerateEnvironmentPreset` so `EditorUI` and `StoryGenerator` share one editable scene-creation path.
- **Next recommended task:** Track 12 — Project 106: Cartoon Character System (`CartoonCharacterBuilder`).
- **Overall task status:** COMPLETED (110 / 136 projects completed, 80.9%).

### Session ID: SESSION-31-12-2026-042

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (106)
- **Project name:** Cartoon Character System (`CartoonCharacterBuilder`)
- **Task assigned:** Implement `CartoonCharacterBuilder` with exaggerated cartoon proportions and squash-and-stretch `BouncyWalk`, `ComedicJump`, and `VictoryDance` animation clips, verified via `CartoonCharacterTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\CartoonCharacter.hpp` & `src\Procedural\CartoonCharacter.cpp`
  - `c:\FrameFlow\tests\CartoonCharacterTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CartoonCharacter.cpp`, `FrameFlowCartoonCharacterTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CartoonCharacterBuilder::SpawnIntoScene`: oversized expressive sphere head, rounded torso/limbs, vibrant cartoon palette, and 6-bone `Skeleton`.
  - `CartoonCharacterBuilder::BuildAnimationClip`: `BouncyWalk`, `ComedicJump` (squash anticipation + vertical apex stretch), and `VictoryDance`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`28/28` tests passed in 1.36s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `28/28` CTest suites (including `CartoonCharacterTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 28`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 106.
- **Decisions made:** Placed `CartoonCharacterBuilder` alongside `BlockCharacterBuilder` in `FrameFlowProcedural` so both stylized character systems share `Skeleton`, `Scene`, and `AnimationClip` cleanly.
- **Next recommended task:** Track 11 — Project 96 & 97: Minecraft Environment Editor & Story Scene Builder.
- **Overall task status:** COMPLETED (111 / 136 projects completed, 81.6%).

### Session ID: SESSION-31-12-2026-043

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (96, 97)
- **Project name:** Minecraft Environment Editor & Story Scene Builder (`EditorUI`)
- **Task assigned:** Add Time-of-Day presets (`Dawn`, `Noon`, `Sunset`, `Midnight`), `Create -> Voxel Block (Grid)`, and `Create -> Cartoon Character Rig` to `EditorUI`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - One-click `Dawn`, `Noon`, `Sunset`, `Midnight` lighting/fog presets in `Scene Lighting`.
  - `Create -> Voxel Block (Grid)` and `Create -> Cartoon Character Rig` menu actions.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`28/28` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `28/28` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 28`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 96 & 97.
- **Decisions made:** Exposed Time-of-Day mood presets directly in `Scene Lighting` so all 4 visual styles can shift atmosphere in a single click.
- **Next recommended task:** Track 5 & 15 — Project 44, 45 & 133: Instanced Rendering & GPU Optimization (`InstancedBatch`).
- **Overall task status:** COMPLETED (113 / 136 projects completed, 83.1%).

### Session ID: SESSION-31-12-2026-044

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 5 (44, 45), Track 15 (133)
- **Project name:** Instanced Rendering & GPU Optimization (`InstancedBatch`)
- **Task assigned:** Implement `InstancedBatch` with `glDrawElementsInstanced` + frustum-culled instance filtering and `drawCallsSaved` telemetry, verified via `InstancedBatchTests`.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\InstancedBatch.hpp` & `src\Renderer\InstancedBatch.cpp`
  - `c:\FrameFlow\tests\InstancedBatchTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `InstancedBatch.cpp`, `FrameFlowInstancedBatchTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `InstancedBatch::FilterVisibleInstances`: zero-allocation frustum culling reporting `totalInstances`, `visibleInstances`, `culledInstances`, and `drawCallsSaved`.
  - `InstancedBatch::CreateGpuResources` / `Draw`: `GL_STREAM_DRAW` instance VBO (`mat4` + `vec4 colorTint`) driving `Mesh::DrawInstanced`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.55s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including `InstancedBatchTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 44, 45 & 133.
- **Decisions made:** Combined `Frustum` culling with `Mesh::DrawInstanced` in `InstancedBatch` so repeated foliage/blocks/props minimize both draw calls and vertex-shader invocations on 4GB VRAM.
- **Next recommended task:** Track 10 — Project 90: Animation Retargeting (`Skeleton::RetargetClip`).
- **Overall task status:** COMPLETED (116 / 136 projects completed, 85.3%).

### Session ID: SESSION-31-12-2026-045

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (90)
- **Project name:** Animation Retargeting (`AnimationClip::RetargetByPartName`)
- **Task assigned:** Implement `AnimationClip::RetargetByPartName` to transfer keyframed clips across character rigs with proportional `positionScale`, verified via `SkeletonTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Animation\Animation.hpp` & `src\Animation\Animation.cpp`
  - `c:\FrameFlow\tests\SkeletonTests.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AnimationClip::RetargetByPartName`: remaps tracks by `targetName` onto target `ObjectId`s while preserving rotations/scales and scaling positions proportionally.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.81s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including updated `SkeletonTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** Initial link failed on locked `FRAMEFLOW.exe`; stopped lingering instance and re-linked cleanly.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 90.
- **Decisions made:** Matched tracks by semantic `targetName` (`LeftArm`, `Head`, etc.) so retargeting works uniformly across `BlockCharacterRig`, `CartoonCharacterRig`, and imported rigs.
- **Next recommended task:** Track 14 — Project 120: Audio Automation (`AudioEnvelope` + ducking).
- **Overall task status:** COMPLETED (117 / 136 projects completed, 86.0%).

### Session ID: SESSION-31-12-2026-046

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (120)
- **Project name:** Audio Automation (`AudioEnvelope` + Dialogue Ducking)
- **Task assigned:** Implement `AudioEnvelope` with keyframed gain automation and `BuildDialogueDucking`, wire into `AudioMixer::MixToStereoWav`, and verify via `AudioTests`.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioEnvelope.hpp` & `src\Audio\AudioEnvelope.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AudioEnvelope.cpp` to `FrameFlowAudio`)
  - `c:\FrameFlow\src\Audio\AudioMixer.hpp` & `src\Audio\AudioMixer.cpp` (wired `gainEnvelope` per-sample evaluation)
  - `c:\FrameFlow\tests\AudioTests.cpp` (added `BuildDialogueDucking` assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AudioEnvelope`: sorted keyframe evaluation + `BuildDialogueDucking` automatic music-bed ducking beneath dialogue windows.
  - `AudioMixer`: applies `clip.gainEnvelope.Evaluate(startSec + tClip)` per sample during stereo WAV mixdown.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.27s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including updated `AudioTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 120.
- **Decisions made:** Built `AudioEnvelope` as a lightweight sorted-point curve evaluated directly inside `AudioMixer::MixToStereoWav` so offline mixdowns and dialogue ducking stay sample-accurate.
- **Next recommended task:** Track 15 — Project 131: Node-Based Editor (`ProceduralNodeGraph`).
- **Overall task status:** COMPLETED (118 / 136 projects completed, 86.8%).

### Session ID: SESSION-31-12-2026-048

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (131)
- **Project name:** Node-Based Procedural Graph (`ProceduralNodeGraph`)
- **Task assigned:** Implement cycle-checked `ProceduralNodeGraph` DAG with typed procedural nodes and deterministic evaluation, verified via `NodeGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\NodeGraph.hpp` & `src\Procedural\NodeGraph.cpp`
  - `c:\FrameFlow\tests\NodeGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `NodeGraph.cpp`, `FrameFlowNodeGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ProceduralNodeGraph`: `ConstantFloat`, `SeedNoise2D`, `Add`, `Multiply`, `Clamp01`, `TerrainHeightOutput` nodes, DFS cycle prevention, and deterministic recursive evaluation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`30/30` tests passed in 1.57s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `30/30` CTest suites (including `NodeGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 30`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 131.
- **Decisions made:** Enforced DFS cycle detection at `AddLink()` time so evaluation is guaranteed to terminate cleanly without runtime cycle guards.
- **Next recommended task:** Track 11, 13 & 15 — Project 99, 116 & 132: Non-Destructive Story Production Pipeline.
- **Overall task status:** COMPLETED (119 / 136 projects completed, 87.5%).

### Session ID: SESSION-31-12-2026-047

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (28–35) Blender-Style UI Redesign
- **Project name:** Blender-Style Editor Interface (`EditorUI`)
- **Task assigned:** Redesign `EditorUI` to match Blender's workspace layout, colors, and ergonomics ("make the ui like blender").
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ApplyBlenderTheme()`: neutral `#2E2E2E`/`#262626` charcoal, `#4772B3` Blender Blue accents, `#E87D0D` active orange highlights.
  - Top bar `Add` menu + `Layout` / `Animation` / `Shading` / `Rendering` workspace tabs.
  - Left/center 75% `3D Viewport` with vertical `T`-panel Tool Shelf (`Select`, `Move`, `Rotate`, `Scale`, `+`) + `Rendered`/`Cel`/`Cartoon`/`Voxel` shading pills, above `Timeline` with frame-numbered ruler and blue playhead bar.
  - Right 25% split vertically: `Outliner` (top 38%) + tabbed `Properties` (`Object`, `Material`, `World`, `Render`, bottom 62%).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Adopted Blender's 75/25 split (Viewport+Timeline left/center, Outliner+Tabbed Properties right) to maximize 3D viewport area on 1280x720 and 1920x1080 laptop screens.
- **Next recommended task:** Track 15 — Project 131: Node-Based Editor (`ProceduralNodeGraph`).
- **Overall task status:** COMPLETED (118 / 136 projects completed, 86.8%).

### Session ID: SESSION-31-12-2026-048

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (131)
- **Project name:** Node-Based Procedural Graph (`ProceduralNodeGraph`)
- **Task assigned:** Implement cycle-checked `ProceduralNodeGraph` DAG with typed procedural nodes and deterministic evaluation, verified via `NodeGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\NodeGraph.hpp` & `src\Procedural\NodeGraph.cpp`
  - `c:\FrameFlow\tests\NodeGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `NodeGraph.cpp`, `FrameFlowNodeGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ProceduralNodeGraph`: `ConstantFloat`, `SeedNoise2D`, `Add`, `Multiply`, `Clamp01`, `TerrainHeightOutput` nodes, DFS cycle prevention, and deterministic recursive evaluation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`30/30` tests passed in 1.57s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `30/30` CTest suites (including `NodeGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 30`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 131.
- **Decisions made:** Enforced DFS cycle detection at `AddLink()` time so evaluation is guaranteed to terminate cleanly without runtime cycle guards.
- **Next recommended task:** Track 11, 13 & 15 — Project 99, 116 & 132: Non-Destructive Story Production Pipeline.
- **Overall task status:** COMPLETED (119 / 136 projects completed, 87.5%).

### Session ID: SESSION-29-12-2026-028

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (28–35) GUI Polish
- **Project name:** FRAMEFLOW Studio GUI Upgrade
- **Task assigned:** Improve the FRAMEFLOW Dear ImGui editor GUI ("improve the gui").
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (linked `FrameFlowProcedural` into `FrameFlowEditor`)
  - `c:\FrameFlow\src\Core\Application.cpp` (synced full `RenderEnvironmentSettings` from `EditorState`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Studio Dark Theme (`ApplyStudioDarkTheme`) with rounded frames, crisp 1px borders, and electric cyan-blue accents.
  - Bottom `StatusBar` showing active visual style, object count, timecode, FPS/ms, and status message.
  - `3D Viewport` toolbar with color-coded Play/Pause, Stop, Gizmos, live Visual Style combo, animation scrub slider, and FPS readout.
  - `Properties Inspector` `Environment & Post-FX` section exposing live Bloom, Atmospheric Fog, Exposure, and Vignette controls.
  - `Scene Hierarchy` and `Asset Browser` live search filters + type badges (`[CUBE]`, `[SPH]`, `[DIR]`, `[SCENE]`, `[WAV]`).
  - `File -> New From Template` (`Minecraft Survival Camp`, `Forest Biome`, `Abandoned City`, `Desert Outpost`) and `Create -> Block Character Rig`.
  - `Timeline` 0.5s ruler sub-ticks, red playhead triangle cap, `[SCN]`/`[ANM]`/`[AUD]` badges, colored `M`/`S`/`L` buttons, and clip hover tooltips.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 2.21s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial compile used `ImGuiCol_TabActive` (renamed to `ImGuiCol_TabSelected` in Dear ImGui 1.93) and `timeline->Clear()`; fixed immediately.
- **Bugs fixed:** Switched to `ImGuiCol_TabSelected` and `timeline->GetTracks().clear()`.
- **Remaining issues:** None.
- **Decisions made:** Synced full `RenderEnvironmentSettings` from `EditorState` into `Application` so users can tune Bloom, Fog, Exposure, and Visual Style live in the GUI.
- **Next recommended task:** Track 10 — Project 85: Rigging Support (`Skeleton::SolveTwoBoneIK`).
- **Overall task status:** COMPLETED (93 / 136 projects completed, 68.4%).

### Session ID: SESSION-29-12-2026-029

- **Date:** 29-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (85)
- **Project name:** Rigging Support (Analytical 2-Bone IK Solver)
- **Task assigned:** Implement `Skeleton::SolveTwoBoneIK` with pole-vector targeting and reach clamping, and verify via `RiggingAndFrustumTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Animation\Skeleton.hpp` & `src\Animation\Skeleton.cpp` (`TwoBoneIKResult`, `Skeleton::SolveTwoBoneIK`)
  - `c:\FrameFlow\tests\RiggingAndFrustumTests.cpp` (reachable/unreachable 2-bone IK + bone-length + pole-vector assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Analytical Law-of-Cosines 2-bone IK solver (`Skeleton::SolveTwoBoneIK`) preserving bone lengths, bending toward pole vector, and clamping unreachable targets cleanly.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 1.98s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites (including updated `RiggingAndFrustumTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial compile missed `#include <algorithm>` in `Skeleton.cpp`; fixed immediately.
- **Bugs fixed:** Added `#include <algorithm>` and `#include <cmath>` to `Skeleton.cpp`.
- **Remaining issues:** Editor startup recovery modal wiring (`AutosaveManager`) remains pending.
- **Decisions made:** Used analytical Law-of-Cosines IK instead of iterative FABRIK/CCD for 2-bone limbs so limb solves are O(1), allocation-free, and exact.
- **Next recommended task:** Track 15 — Project 135: Crash Recovery (Editor Startup Recovery & Autosave Wiring).
- **Overall task status:** COMPLETED (94 / 136 projects completed, 69.1%).

### Session ID: SESSION-31-12-2026-030

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (135)
- **Project name:** Crash Recovery (Editor & Application Wiring)
- **Task assigned:** Wire `AutosaveManager` into `Application` and `EditorUI` with periodic autosave, clean-exit cleanup, manual snapshot trigger, and startup recovery modal.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (`DrawRecoveryDialog`, `File -> Save Recovery Snapshot`)
  - `c:\FrameFlow\src\Core\Application.cpp` (30s periodic autosave, recovery load/discard, clean-exit snapshot & folder cleanup)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Background 30-second dirty-state atomic autosave into `.frameflow_recovery/autosave_recovery.json`.
  - Centered Crash Recovery modal on startup when a recovery snapshot is detected (`Restore Scene` / `Discard Snapshot`).
  - Clean shutdown removes temporary recovery snapshot and directory automatically.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`20/20` tests passed in 2.99s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `20/20` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 20`, `ErrLen=0`).
- **Bugs discovered:** Initial `edit_file` matched `viewportLdrFbo.Shutdown()` inside two early-return blocks in `Application.cpp`; cleaned up immediately.
- **Bugs fixed:** Removed recovery cleanup from early error branches; kept strictly at clean exit.
- **Remaining issues:** None for Project 135.
- **Decisions made:** Placed recovery snapshot under `.frameflow_recovery/` in the active workspace and automatically removed it on clean exit so normal runs leave zero clutter.
- **Next recommended task:** Track 13 — Project 111: Weather System (`WeatherSystem`).
- **Overall task status:** COMPLETED (95 / 136 projects completed, 69.9%).

### Session ID: SESSION-31-12-2026-031

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (111)
- **Project name:** Weather System
- **Task assigned:** Implement `WeatherSystem` (`Clear`, `Rain`, `Storm` with lightning flashes + wind, `Snow`, `Ash`) driving `ParticleSystem` + fog/lighting/wetness modulation, wire into `Application` & `EditorUI`, and verify via CTest.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\WeatherSystem.hpp` & `src\Renderer\WeatherSystem.cpp`
  - `c:\FrameFlow\tests\WeatherSystemTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `WeatherSystem.cpp`, `FrameFlowWeatherSystemTests`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (added `Weather` combo + `Weather Intensity` slider in `Environment & Post-FX`)
  - `c:\FrameFlow\src\Core\Application.cpp` (RAII `WeatherSystem` GPU lifecycle, update, and HDR draw pass)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `WeatherSystem` with `Clear`, `Rain`, `Storm` (procedural lightning flashes), `Snow`, `Ash` presets, wind velocity, wetness ramp, and fog/sun modulation.
  - Live `Weather` and `Weather Intensity` controls in `Properties Inspector -> Environment & Post-FX`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`21/21` tests passed in 1.48s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `21/21` CTest suites (including `WeatherSystemTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 21`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 111.
- **Decisions made:** Owned a bounded 2048-particle `ParticleSystem` inside `WeatherSystem` with explicit `DestroyGpuResources()` before `Shutdown()` to guarantee zero GL/memory leaks.
- **Next recommended task:** Track 15 — Project 130 & 134: Asset Cache & Memory Budget Manager (`AssetCache`).
- **Overall task status:** COMPLETED (96 / 136 projects completed, 70.6%).

### Session ID: SESSION-31-12-2026-032

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (130, 134)
- **Project name:** Asset Cache System & Memory Budget Manager (`AssetCache`)
- **Task assigned:** Implement `AssetCache` with LRU eviction, path deduplication, RAM byte accounting, and `TrimUnused()` eviction, verified via `AssetCacheTests`.
- **Files created:**
  - `c:\FrameFlow\src\Assets\AssetCache.hpp` & `src\Assets\AssetCache.cpp`
  - `c:\FrameFlow\tests\AssetCacheTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AssetCache.cpp`, `FrameFlowAssetCacheTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AssetCache`: `LoadOrGetModel`, `PutModel`, `FindModel`, `Evict`, `TrimUnused`, `Clear`, `EstimateModelBytes`, and `MemoryBudgetStats` (hits, misses, evictions, used/budget bytes).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`22/22` tests passed in 1.25s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `22/22` CTest suites (including `AssetCacheTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 22`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 130 & 134.
- **Decisions made:** Used `std::shared_ptr<const ImportedModel>` + `std::list` LRU order in `AssetCache` so active scene references (`use_count() > 1`) are preserved by `TrimUnused()` while unreferenced assets reclaim RAM immediately.
- **Next recommended task:** Track 12 — Project 103 & 105: Facial Expression & Stylized Action Animation.
- **Overall task status:** COMPLETED (98 / 136 projects completed, 72.1%).

### Session ID: SESSION-31-12-2026-033

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (103, 105)
- **Project name:** Facial Expression System & Stylized Action Animation
- **Task assigned:** Implement `FacialExpressionController` (emotion presets, smooth blending, auto-blink) and `StylizedActionBuilder` (`Dash`, `JumpArc`, `HitStopShake`, `SwordSlash`), verified via `FacialExpressionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Animation\FacialExpression.hpp` & `src\Animation\FacialExpression.cpp`
  - `c:\FrameFlow\tests\FacialExpressionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FacialExpression.cpp`, `FrameFlowFacialExpressionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `FacialExpressionController`: `Neutral`, `Happy`, `Angry`, `Surprised`, `Sad`, `Blink`, `Speaking` blend weights + smooth interpolation + automatic blink pulse.
  - `StylizedActionBuilder`: procedural keyframed clips for `Dash`, `JumpArc`, `HitStopShake` (`InterpolationMode::Step`), and `SwordSlash`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`23/23` tests passed in 1.67s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `23/23` CTest suites (including `FacialExpressionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 23`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 103 & 105.
- **Decisions made:** Built `StylizedActionBuilder` atop `AnimationClip` + `InterpolationMode::Step` / `EaseInOut` so stylized anime/cartoon clips drop straight onto the Timeline and `AnimationController`.
- **Next recommended task:** Track 11 & 13 — Project 95 & 114: Cinematic Camera Rig & Effects (`CinematicCameraRig`).
- **Overall task status:** COMPLETED (100 / 136 projects completed, 73.5%).

### Session ID: SESSION-31-12-2026-034

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (95), Track 13 (114)
- **Project name:** Cinematic Camera Rig (`CinematicCameraRig`)
- **Task assigned:** Implement `CinematicCameraRig` supporting Dolly, Orbit, Crane, Look-At tracking, FOV ramps, and damped handheld trauma shake, verified via `CinematicCameraTests`.
- **Files created:**
  - `c:\FrameFlow\src\Scene\CinematicCameraRig.hpp` & `src\Scene\CinematicCameraRig.cpp`
  - `c:\FrameFlow\tests\CinematicCameraTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CinematicCameraRig.cpp`, `FrameFlowCinematicCameraTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CinematicCameraRig`: `Dolly`, `Orbit`, `Crane`, `HandheldLookAt` modes, smoothstep interpolation, dynamic FOV ramping, and quadratic trauma-damped handheld camera shake.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`24/24` tests passed in 2.60s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `24/24` CTest suites (including `CinematicCameraTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 24`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Post-process film grain & chromatic aberration remain pending for Project 114.
- **Decisions made:** Built `CinematicCameraRig` as a stateless-per-evaluation rig operating on `Camera` so shots remain scrubbable and deterministic on the Timeline.
- **Next recommended task:** Track 13 — Project 114: Cinematic Camera Effects (Film Grain & Chromatic Aberration).
- **Overall task status:** COMPLETED (101 / 136 projects completed, 74.3%).

### Session ID: SESSION-31-12-2026-035

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (114)
- **Project name:** Cinematic Camera Effects (Post-Process Stack)
- **Task assigned:** Add Chromatic Aberration, Film Grain, Contrast, and Saturation grading to `RenderEnvironmentSettings`, `kPostFragmentShader`, and `EditorUI` (`Environment & Post-FX`).
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` & `src\Renderer\Renderer.cpp` (`chromaticAberration`, `filmGrain`, `contrast`, `saturation` uniforms and shader pass)
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (live Post-FX sliders in `Properties Inspector`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Radial chromatic aberration, ACES contrast/saturation color grading, vignette, gamma, and hash-based film grain in `kPostFragmentShader`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`24/24` tests passed in 2.33s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `24/24` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 24`, `ErrLen=0`).
- **Bugs discovered:** Earlier link step hit `Permission denied` on `FRAMEFLOW.exe` due to an open instance; stopped process and linked cleanly.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 114.
- **Decisions made:** Folded chromatic aberration, grading, and film grain directly into the single HDR-to-LDR ACES pass to avoid extra full-screen FBO passes on the 4GB VRAM RTX 3050.
- **Next recommended task:** Track 13 — Project 113: Destruction Effects (`FractureDebrisSystem`).
- **Overall task status:** COMPLETED (102 / 136 projects completed, 75.0%).

### Session ID: SESSION-31-12-2026-036

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (113)
- **Project name:** Destruction Effects (`FractureDebrisSystem`)
- **Task assigned:** Implement `FractureDebrisSystem` for procedural debris chunks, ballistic gravity, angular spin, and ground bounce, verified via `DestructionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\DestructionEffects.hpp` & `src\Procedural\DestructionEffects.cpp`
  - `c:\FrameFlow\tests\DestructionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `DestructionEffects.cpp`, `FrameFlowDestructionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `FractureDebrisSystem`: `TriggerFracture`, `Update` (gravity, spin, restitution ground bounce, settling), `Clear`, and `GetActiveCount`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`25/25` tests passed in 1.22s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `25/25` CTest suites (including `DestructionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 25`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 113.
- **Decisions made:** Spawned debris as real `SceneObject` cubes via `SeededRng` so debris fragments remain editable and deterministic on replay.
- **Next recommended task:** Track 11 — Project 94: Character Interaction System (`CharacterInteractionSystem`).
- **Overall task status:** COMPLETED (103 / 136 projects completed, 75.7%).

### Session ID: SESSION-31-12-2026-037

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (94)
- **Project name:** Character Interaction System (`CharacterInteractionSystem`)
- **Task assigned:** Implement `CharacterInteractionSystem` for prop pickup/hold reparenting, world drop, and door/chest state toggling, verified via `CharacterInteractionTests`.
- **Files created:**
  - `c:\FrameFlow\src\Animation\CharacterInteraction.hpp` & `src\Animation\CharacterInteraction.cpp`
  - `c:\FrameFlow\tests\CharacterInteractionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CharacterInteraction.cpp`, `FrameFlowCharacterInteractionTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CharacterInteractionSystem`: `RegisterProp`, `PickupProp`, `DropProp`, `ToggleDoorOrChest`, `FindProp`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`26/26` tests passed in 1.49s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `26/26` CTest suites (including `CharacterInteractionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 26`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 94.
- **Decisions made:** Used `Scene::ReparentObject` + `UpdateWorldTransforms()` directly in `CharacterInteractionSystem` so held props inherit character limb motion automatically without custom transform duplication.
- **Next recommended task:** Track 14 — Project 118 & 119: Sound Effects & Voiceover Cue System (`AudioCueLibrary`).
- **Overall task status:** COMPLETED (104 / 136 projects completed, 76.5%).

### Session ID: SESSION-31-12-2026-038

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (118, 119)
- **Project name:** Sound Effects & Voiceover Cue System (`AudioCueLibrary`)
- **Task assigned:** Implement procedural SFX WAV synthesis (`Footstep`, `Impact`, `DoorCreak`, `Explosion`, `SwordWhoosh`) and timed voiceover/subtitle cues (`.srt` export + `AudioMixClip` generation), verified via `AudioTests`.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioCueLibrary.hpp` & `src\Audio\AudioCueLibrary.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AudioCueLibrary.cpp` to `FrameFlowAudio`)
  - `c:\FrameFlow\tests\AudioTests.cpp` (added SFX synthesis, active subtitle lookup, voiceover mix clip, and SRT formatting assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AudioCueLibrary::SynthesizeStereoSfx` & `ExportSfxWav`: procedural PCM16 WAV synthesis for 5 core animation/world SFX presets.
  - `AudioCueLibrary::AddSubtitleCue`, `GetActiveSubtitle`, `BuildVoiceoverMixClips`, `ExportSubtitlesSrt`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`26/26` tests passed in 1.92s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `26/26` CTest suites (including expanded `AudioTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 26`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 118 & 119.
- **Decisions made:** Synthesized SFX procedurally in pure C++ so unit tests and templates never depend on copyrighted external WAV assets.
- **Next recommended task:** Track 15 — Project 129: Selective Regeneration (`DependencyGraph`).
- **Overall task status:** COMPLETED (106 / 136 projects completed, 77.9%).

### Session ID: SESSION-31-12-2026-039

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (129)
- **Project name:** Selective Regeneration (`DependencyGraph`)
- **Task assigned:** Implement `DependencyGraph` isolating visual/camera/lighting hashes from audio track hashes and emitting minimal dirty visual frame ranges for `FrameCache`, verified via `DependencyGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Core\DependencyGraph.hpp` & `src\Core\DependencyGraph.cpp`
  - `c:\FrameFlow\tests\DependencyGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `DependencyGraph.cpp` to `FrameFlowCore`, added `FrameFlowDependencyGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `DependencyGraph`: `SetNodeRange`, `MarkChanged`, `ComputeVisualFrameHash`, `ComputeAudioMixHash`, `ConsumeDirtyVisualRanges`, `ConsumeAudioDirty`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 2.36s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including `DependencyGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 129.
- **Decisions made:** Separated `AudioTrack` hashing from `ComputeVisualFrameHash(frameIndex)` so audio-only edits never invalidate cached visual frames.
- **Next recommended task:** Track 14 & 15 — Project 123, 127 & 128: AI Character & Environment Assignment.
- **Overall task status:** COMPLETED (107 / 136 projects completed, 78.7%).

### Session ID: SESSION-31-12-2026-040

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (123), Track 15 (127, 128)
- **Project name:** AI Character & Environment Assignment (`StoryGenerator`)
- **Task assigned:** Connect `StoryGenerator::BuildEditableProjectFromPlan` to `WorldGenerator` + `BlockCharacterBuilder` so prompts automatically populate matching environments, articulated rigs, and limb animations.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (linked `FrameFlowProcedural` into `FrameFlowAI`)
  - `c:\FrameFlow\src\AI\StoryGenerator.cpp` (automatic style-to-preset mapping, `WorldGenerator::GenerateEnvironmentPreset`, and limb animation track assignment)
  - `c:\FrameFlow\tests\StoryGeneratorTests.cpp` (verified generated environment props + articulated character + limb/root tracks)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `StoryGenerator::BuildEditableProjectFromPlan` now populates full `SurvivalCamp`, `AbandonedCity`, `DesertOutpost`, or `ForestBiome` environments plus an articulated `BlockCharacterRig` and limb animation tracks.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 1.29s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including updated `StoryGeneratorTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Interactive per-track AI suggestion commands in `EditorUI` remain pending for Projects 127 & 128.
- **Decisions made:** Mapped each `VisualStyle` in `StoryGenerator` to a deterministic `EnvironmentPreset` so every generated story produces an immediately rich, editable 3D world.
- **Next recommended task:** Track 12 & 13 — Project 104 & 115: Anime & Realistic Environment Generators.
- **Overall task status:** COMPLETED (108 / 136 projects completed, 79.4%).

### Session ID: SESSION-31-12-2026-041

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (104), Track 13 (115)
- **Project name:** Anime & Realistic Environment Generators (`CherryBlossomShrine` & `ZombieApocalypseStreet`)
- **Task assigned:** Add `CherryBlossomShrine` and `ZombieApocalypseStreet` presets to `WorldGenerator` and `EditorUI` (`File -> New From Template`), verified via `WorldGeneratorTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Procedural\WorldGenerator.hpp` & `src\Procedural\WorldGenerator.cpp`
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (added template menu items for both new presets)
  - `c:\FrameFlow\tests\WorldGeneratorTests.cpp` (assertions for `ToriiTopBeam`, `RoadBarricadeA`, `AbandonedVehicle`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `EnvironmentPreset::CherryBlossomShrine`: Torii gate pillars/beams, sakura blossom trees, warm sunset directional light, and `ShrineTraveler` rig.
  - `EnvironmentPreset::ZombieApocalypseStreet`: city grid, angled street barricade, abandoned vehicle hull, overcast lighting + red flare point light, and `SurvivorScout` sprint rig.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`27/27` tests passed in 1.41s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `27/27` CTest suites (including expanded `WorldGeneratorTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 27`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 104 & 115.
- **Decisions made:** Unified all 6 world templates inside `WorldGenerator::GenerateEnvironmentPreset` so `EditorUI` and `StoryGenerator` share one editable scene-creation path.
- **Next recommended task:** Track 12 — Project 106: Cartoon Character System (`CartoonCharacterBuilder`).
- **Overall task status:** COMPLETED (110 / 136 projects completed, 80.9%).

### Session ID: SESSION-31-12-2026-042

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (106)
- **Project name:** Cartoon Character System (`CartoonCharacterBuilder`)
- **Task assigned:** Implement `CartoonCharacterBuilder` with exaggerated cartoon proportions and squash-and-stretch `BouncyWalk`, `ComedicJump`, and `VictoryDance` animation clips, verified via `CartoonCharacterTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\CartoonCharacter.hpp` & `src\Procedural\CartoonCharacter.cpp`
  - `c:\FrameFlow\tests\CartoonCharacterTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CartoonCharacter.cpp`, `FrameFlowCartoonCharacterTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CartoonCharacterBuilder::SpawnIntoScene`: oversized expressive sphere head, rounded torso/limbs, vibrant cartoon palette, and 6-bone `Skeleton`.
  - `CartoonCharacterBuilder::BuildAnimationClip`: `BouncyWalk`, `ComedicJump` (squash anticipation + vertical apex stretch), and `VictoryDance`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`28/28` tests passed in 1.36s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `28/28` CTest suites (including `CartoonCharacterTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 28`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 106.
- **Decisions made:** Placed `CartoonCharacterBuilder` alongside `BlockCharacterBuilder` in `FrameFlowProcedural` so both stylized character systems share `Skeleton`, `Scene`, and `AnimationClip` cleanly.
- **Next recommended task:** Track 11 — Project 96 & 97: Minecraft Environment Editor & Story Scene Builder.
- **Overall task status:** COMPLETED (111 / 136 projects completed, 81.6%).

### Session ID: SESSION-31-12-2026-043

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (96, 97)
- **Project name:** Minecraft Environment Editor & Story Scene Builder (`EditorUI`)
- **Task assigned:** Add Time-of-Day presets (`Dawn`, `Noon`, `Sunset`, `Midnight`), `Create -> Voxel Block (Grid)`, and `Create -> Cartoon Character Rig` to `EditorUI`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - One-click `Dawn`, `Noon`, `Sunset`, `Midnight` lighting/fog presets in `Scene Lighting`.
  - `Create -> Voxel Block (Grid)` and `Create -> Cartoon Character Rig` menu actions.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`28/28` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `28/28` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 28`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 96 & 97.
- **Decisions made:** Exposed Time-of-Day mood presets directly in `Scene Lighting` so all 4 visual styles can shift atmosphere in a single click.
- **Next recommended task:** Track 5 & 15 — Project 44, 45 & 133: Instanced Rendering & GPU Optimization (`InstancedBatch`).
- **Overall task status:** COMPLETED (113 / 136 projects completed, 83.1%).

### Session ID: SESSION-31-12-2026-044

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 5 (44, 45), Track 15 (133)
- **Project name:** Instanced Rendering & GPU Optimization (`InstancedBatch`)
- **Task assigned:** Implement `InstancedBatch` with `glDrawElementsInstanced` + frustum-culled instance filtering and `drawCallsSaved` telemetry, verified via `InstancedBatchTests`.
- **Files created:**
  - `c:\FrameFlow\src\Renderer\InstancedBatch.hpp` & `src\Renderer\InstancedBatch.cpp`
  - `c:\FrameFlow\tests\InstancedBatchTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `InstancedBatch.cpp`, `FrameFlowInstancedBatchTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `InstancedBatch::FilterVisibleInstances`: zero-allocation frustum culling reporting `totalInstances`, `visibleInstances`, `culledInstances`, and `drawCallsSaved`.
  - `InstancedBatch::CreateGpuResources` / `Draw`: `GL_STREAM_DRAW` instance VBO (`mat4` + `vec4 colorTint`) driving `Mesh::DrawInstanced`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.55s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including `InstancedBatchTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 44, 45 & 133.
- **Decisions made:** Combined `Frustum` culling with `Mesh::DrawInstanced` in `InstancedBatch` so repeated foliage/blocks/props minimize both draw calls and vertex-shader invocations on 4GB VRAM.
- **Next recommended task:** Track 10 — Project 90: Animation Retargeting (`Skeleton::RetargetClip`).
- **Overall task status:** COMPLETED (116 / 136 projects completed, 85.3%).

### Session ID: SESSION-31-12-2026-045

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (90)
- **Project name:** Animation Retargeting (`AnimationClip::RetargetByPartName`)
- **Task assigned:** Implement `AnimationClip::RetargetByPartName` to transfer keyframed clips across character rigs with proportional `positionScale`, verified via `SkeletonTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Animation\Animation.hpp` & `src\Animation\Animation.cpp`
  - `c:\FrameFlow\tests\SkeletonTests.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AnimationClip::RetargetByPartName`: remaps tracks by `targetName` onto target `ObjectId`s while preserving rotations/scales and scaling positions proportionally.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.81s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including updated `SkeletonTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** Initial link failed on locked `FRAMEFLOW.exe`; stopped lingering instance and re-linked cleanly.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 90.
- **Decisions made:** Matched tracks by semantic `targetName` (`LeftArm`, `Head`, etc.) so retargeting works uniformly across `BlockCharacterRig`, `CartoonCharacterRig`, and imported rigs.
- **Next recommended task:** Track 14 — Project 120: Audio Automation (`AudioEnvelope` + ducking).
- **Overall task status:** COMPLETED (117 / 136 projects completed, 86.0%).

### Session ID: SESSION-31-12-2026-046

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 14 (120)
- **Project name:** Audio Automation (`AudioEnvelope` + Dialogue Ducking)
- **Task assigned:** Implement `AudioEnvelope` with keyframed gain automation and `BuildDialogueDucking`, wire into `AudioMixer::MixToStereoWav`, and verify via `AudioTests`.
- **Files created:**
  - `c:\FrameFlow\src\Audio\AudioEnvelope.hpp` & `src\Audio\AudioEnvelope.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `AudioEnvelope.cpp` to `FrameFlowAudio`)
  - `c:\FrameFlow\src\Audio\AudioMixer.hpp` & `src\Audio\AudioMixer.cpp` (wired `gainEnvelope` per-sample evaluation)
  - `c:\FrameFlow\tests\AudioTests.cpp` (added `BuildDialogueDucking` assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `AudioEnvelope`: sorted keyframe evaluation + `BuildDialogueDucking` automatic music-bed ducking beneath dialogue windows.
  - `AudioMixer`: applies `clip.gainEnvelope.Evaluate(startSec + tClip)` per sample during stereo WAV mixdown.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.27s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites (including updated `AudioTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 120.
- **Decisions made:** Built `AudioEnvelope` as a lightweight sorted-point curve evaluated directly inside `AudioMixer::MixToStereoWav` so offline mixdowns and dialogue ducking stay sample-accurate.
- **Next recommended task:** Track 15 — Project 131: Node-Based Editor (`ProceduralNodeGraph`).
- **Overall task status:** COMPLETED (118 / 136 projects completed, 86.8%).

### Session ID: SESSION-31-12-2026-048

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (131)
- **Project name:** Node-Based Procedural Graph (`ProceduralNodeGraph`)
- **Task assigned:** Implement cycle-checked `ProceduralNodeGraph` DAG with typed procedural nodes and deterministic evaluation, verified via `NodeGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\NodeGraph.hpp` & `src\Procedural\NodeGraph.cpp`
  - `c:\FrameFlow\tests\NodeGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `NodeGraph.cpp`, `FrameFlowNodeGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ProceduralNodeGraph`: `ConstantFloat`, `SeedNoise2D`, `Add`, `Multiply`, `Clamp01`, `TerrainHeightOutput` nodes, DFS cycle prevention, and deterministic recursive evaluation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`30/30` tests passed in 1.57s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `30/30` CTest suites (including `NodeGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 30`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 131.
- **Decisions made:** Enforced DFS cycle detection at `AddLink()` time so evaluation is guaranteed to terminate cleanly without runtime cycle guards.
- **Next recommended task:** Track 11, 13 & 15 — Project 99, 116 & 132: Non-Destructive Story Production Pipeline.
- **Overall task status:** COMPLETED (119 / 136 projects completed, 87.5%).

### Session ID: SESSION-31-12-2026-047

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (28–35) Blender-Style UI Redesign
- **Project name:** Blender-Style Editor Interface (`EditorUI`)
- **Task assigned:** Redesign `EditorUI` to match Blender's workspace layout, colors, and ergonomics ("make the ui like blender").
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ApplyBlenderTheme()`: neutral `#2E2E2E`/`#262626` charcoal, `#4772B3` Blender Blue accents, `#E87D0D` active orange highlights.
  - Top bar `Add` menu + `Layout` / `Animation` / `Shading` / `Rendering` workspace tabs.
  - Left/center 75% `3D Viewport` with vertical `T`-panel Tool Shelf (`Select`, `Move`, `Rotate`, `Scale`, `+`) + `Rendered`/`Cel`/`Cartoon`/`Voxel` shading pills, above `Timeline` with frame-numbered ruler and blue playhead bar.
  - Right 25% split vertically: `Outliner` (top 38%) + tabbed `Properties` (`Object`, `Material`, `World`, `Render`, bottom 62%).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`29/29` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `29/29` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 29`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Adopted Blender's 75/25 split (Viewport+Timeline left/center, Outliner+Tabbed Properties right) to maximize 3D viewport area on 1280x720 and 1920x1080 laptop screens.
- **Next recommended task:** Track 15 — Project 131: Node-Based Editor (`ProceduralNodeGraph`).
- **Overall task status:** COMPLETED (118 / 136 projects completed, 86.8%).

### Session ID: SESSION-31-12-2026-048

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (131)
- **Project name:** Node-Based Procedural Graph (`ProceduralNodeGraph`)
- **Task assigned:** Implement cycle-checked `ProceduralNodeGraph` DAG with typed procedural nodes and deterministic evaluation, verified via `NodeGraphTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\NodeGraph.hpp` & `src\Procedural\NodeGraph.cpp`
  - `c:\FrameFlow\tests\NodeGraphTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `NodeGraph.cpp`, `FrameFlowNodeGraphTests`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `ProceduralNodeGraph`: `ConstantFloat`, `SeedNoise2D`, `Add`, `Multiply`, `Clamp01`, `TerrainHeightOutput` nodes, DFS cycle prevention, and deterministic recursive evaluation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`30/30` tests passed in 1.57s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `30/30` CTest suites (including `NodeGraphTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 30`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 131.
- **Decisions made:** Enforced DFS cycle detection at `AddLink()` time so evaluation is guaranteed to terminate cleanly without runtime cycle guards.
- **Next recommended task:** Track 11, 13 & 15 — Project 99, 116 & 132: Non-Destructive Story Production Pipeline.
- **Overall task status:** COMPLETED (119 / 136 projects completed, 87.5%).

### Session ID: SESSION-31-12-2026-049

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 11 (99), Track 13 (116), Track 15 (132)
- **Project name:** End-to-End Non-Destructive Story Production (`StoryProductionTests`)
- **Task assigned:** Verify end-to-end Minecraft Survival + Realistic Zombie Apocalypse story production, non-destructive editing, selective regeneration, and audio mixdown in `StoryProductionTests`.
- **Files created:**
  - `c:\FrameFlow\tests\StoryProductionTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `FrameFlowStoryProductionTests`)
  - `c:\FrameFlow\src\AI\StoryGenerator.cpp` (prompt keyword routing to `ZombieApocalypseStreet` & `CherryBlossomShrine`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - End-to-end verification of `StoryGenerator` -> `SceneSerializer` -> `DependencyGraph` + `FrameCache` -> `AudioCueLibrary` + `AudioEnvelope` + `AudioMixer` -> `CinematicCameraRig` + `WeatherSystem` + `FractureDebrisSystem`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`31/31` tests passed in 1.44s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `31/31` CTest suites (including `StoryProductionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 31`, `ErrLen=0`).
- **Bugs discovered:** `StoryGenerator` didn't route `"zombie"`/`"apocalypse"` prompts to `ZombieApocalypseStreet`; caught by `StoryProductionTests` and fixed immediately.
- **Bugs fixed:** Added prompt keyword routing in `StoryGenerator::BuildEditableProjectFromPlan`.
- **Remaining issues:** None for Projects 99, 116 & 132.
- **Decisions made:** Enforced end-to-end integration testing across all 4 visual styles and audio/cache/camera subsystems before final release packaging.
- **Next recommended task:** Track 12 — Project 102: Anime Material System.
- **Overall task status:** COMPLETED (122 / 136 projects completed, 89.7%).

### Session ID: SESSION-31-12-2026-050

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 12 (102)
- **Project name:** Anime Material System
- **Task assigned:** Add configurable Anime Cel `shadowTint`, `rimStrength`, and `celSpecThreshold` to `Material`, `RenderComponent`, `kLitFragmentShader`, `Application`, and `EditorUI`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Material.hpp` & `src\Renderer\Material.cpp`
  - `c:\FrameFlow\src\Scene\SceneObject.hpp`
  - `c:\FrameFlow\src\Renderer\Renderer.cpp` (`uMaterial.shadowTint`, `uMaterial.rimStrength`, `uMaterial.celSpecThreshold`)
  - `c:\FrameFlow\src\Core\Application.cpp`
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (`Properties -> Material` Anime sliders)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Per-object Anime Cel shadow tinting, Fresnel rim highlight intensity, and crisp specular step threshold controls.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`31/31` tests passed in 2.63s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `31/31` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 31`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 102.
- **Decisions made:** Extended the unified `MaterialUniforms` struct so Anime Cel materials work on both standard `Mesh` and GPU-skinned `SkinnedMesh` without separate shader compilations.
- **Next recommended task:** Track 15 — Project 136: FRAMEFLOW Release (Release build & verification).
- **Overall task status:** COMPLETED (123 / 136 projects completed, 90.4%).

### Session ID: SESSION-31-12-2026-051

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (136)
- **Project name:** FRAMEFLOW Release (Release Build & QA Verification)
- **Task assigned:** Configure and build Release target (`build_release/`), run all 31 CTests in Release mode, verify `FRAMEFLOW.exe` Release runtime launch/close, and fix any Release-only warnings.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\.gitignore` (added `/build_release/`)
  - `c:\FrameFlow\tests\CartoonCharacterTests.cpp` (silenced Release `-Wunused-variable` on `torso` under `-DNDEBUG`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Clean `-DCMAKE_BUILD_TYPE=Release` build (`build_release/bin/FRAMEFLOW.exe`) passing all 31 CTest suites with zero warnings.
- **Commands executed:**
  - `cmake -S "c:\FrameFlow" -B "c:\FrameFlow\build_release" -G Ninja -DCMAKE_BUILD_TYPE=Release`
  - `cmake --build "c:\FrameFlow\build_release"` (zero warnings after `CartoonCharacterTests.cpp` fix)
  - `ctest --test-dir "c:\FrameFlow\build_release" --output-on-failure` (`31/31` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build_release\bin\FRAMEFLOW.exe` (`ReleaseTitle=FRAMEFLOW Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors in Release).
- **Tests performed:** `31/31` Release CTest suites + live `build_release/bin/FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 31`, `ErrLen=0`).
- **Bugs discovered:** `-Wunused-variable` on `torso` in `CartoonCharacterTests.cpp` when `assert()` compiled out in Release; fixed immediately.
- **Bugs fixed:** Added `(void)torso;` in `CartoonCharacterTests.cpp`.
- **Remaining issues:** Optional enhancements (`Project 24` gizmo drag, `Project 28` ImGui docking branch, `Project 127–128` interactive AI UI).
- **Decisions made:** Kept both `build/` (Debug) and `build_release/` (Release) ignored in `.gitignore` and verified both pass all 31 CTest suites.
- **Next recommended task:** Track 3 — Project 24: Transform Gizmos (Interactive Ray-Plane Dragging).
- **Overall task status:** COMPLETED (124 / 136 projects completed, 91.2%).

### Session ID: SESSION-31-12-2026-052

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 3 (24)
- **Project name:** Transform Gizmos (`TransformGizmo`)
- **Task assigned:** Implement `TransformGizmo` ray-segment axis hit-testing & ray-plane drag projection and wire into `Application` viewport picking, verified via `TransformGizmoTests`.
- **Files created:**
  - `c:\FrameFlow\src\Scene\TransformGizmo.hpp` & `src\Scene\TransformGizmo.cpp`
  - `c:\FrameFlow\tests\TransformGizmoTests.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `TransformGizmo.cpp`, `FrameFlowTransformGizmoTests`)
  - `c:\FrameFlow\src\Core\Application.cpp` (wired `TransformGizmo::HitTestAxis` into viewport click handling)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `TransformGizmo::HitTestAxis` and `ComputeAxisDragDelta` wired to Blender `T`-panel `Move`/`Rotate`/`Scale` modes.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.36s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites (including `TransformGizmoTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 24.
- **Decisions made:** Tested gizmo axis hit before object AABB picking on viewport clicks so axis handles always take priority over object selection.
- **Next recommended task:** Track 15 — Project 127 & 128: AI Character & Environment Assistance UI.
- **Overall task status:** COMPLETED (125 / 136 projects completed, 91.9%).

### Session ID: SESSION-31-12-2026-053

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 15 (127, 128)
- **Project name:** AI Character & Environment Assistance UI (`EditorUI`)
- **Task assigned:** Add `AI Story & Scene Assistant` panel to `EditorUI` wired to `StoryGenerator`, `WeatherSystem` mood presets, and `BlockCharacterBuilder` / `CartoonCharacterBuilder`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (linked `FrameFlowAI` into `FrameFlowEditor`)
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` & `src\Editor\EditorUI.cpp` (`DrawAiAssistantPanel`, `View -> AI Assistant`, top bar `AI Assistant` toggle)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Interactive prompt-to-editable-scene generator, `Suggest Storm Mood`, `Add Block Hero`, and `Add Cartoon Hero` buttons inside `AI Story & Scene Assistant`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.23s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** Initial `CMakeLists.txt` edit accidentally added `FrameFlowAI` to itself and `EditorUI.cpp` had a duplicate `DrawAiAssistantPanel`; caught and fixed immediately.
- **Bugs fixed:** Removed self-link in `CMakeLists.txt` and duplicate function in `EditorUI.cpp`.
- **Remaining issues:** None for Projects 127 & 128.
- **Decisions made:** Placed AI assistance in a toggleable panel accessible from both the top bar and `View -> AI Assistant` so it stays out of the way until needed.
- **Next recommended task:** Track 13 — Project 108: Advanced Material Rendering (PBR Metallic/Roughness).
- **Overall task status:** COMPLETED (127 / 136 projects completed, 93.4%).

### Session ID: SESSION-31-12-2026-054

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (108)
- **Project name:** Advanced Material Rendering (PBR Metallic/Roughness)
- **Task assigned:** Add `metallic`, `roughness`, and Schlick Fresnel shading to `Material`, `RenderComponent`, `kLitFragmentShader`, `Application`, and `EditorUI` (`Properties -> Material`).
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Material.hpp` & `src\Renderer\Material.cpp`
  - `c:\FrameFlow\src\Scene\SceneObject.hpp`
  - `c:\FrameFlow\src\Renderer\Renderer.cpp` (`uMaterial.metallic`, `uMaterial.roughness`, Schlick Fresnel `F0`)
  - `c:\FrameFlow\src\Core\Application.cpp`
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (`Metallic` & `Roughness` sliders)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Physically plausible `metallic` & `roughness` shading with Schlick Fresnel `F0` in `RealisticLit` mode while keeping Anime/Cartoon/Voxel modes untouched.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 2.39s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 108.
- **Decisions made:** Applied metallic/roughness Schlick Fresnel strictly in `uStyleMode == 0` (`RealisticLit`) so Cel/Cartoon/Voxel stylized modes preserve their exact artistic look.
- **Next recommended task:** Track 10 — Project 89: Facial Animation (`FacialAnimationTrack` + viseme/dialogue hooks).
- **Overall task status:** COMPLETED (128 / 136 projects completed, 94.1%).

### Session ID: SESSION-31-12-2026-055

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (89)
- **Project name:** Facial Animation (`FacialAnimationTrack`)
- **Task assigned:** Implement `FacialAnimationTrack` for timed emotion keyframes and dialogue lip-sync `mouthOpen` viseme oscillation, verified via `FacialExpressionTests`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Animation\FacialExpression.hpp` & `src\Animation\FacialExpression.cpp` (`FacialKeyframe`, `FacialAnimationTrack`)
  - `c:\FrameFlow\tests\FacialExpressionTests.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `FacialAnimationTrack`: `AddKeyframe`, `AddDialogueWindow`, `EvaluateAt(timeSeconds, syllableHz)` driving emotion weights and `mouthOpen` lip-sync oscillation.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.62s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites (including updated `FacialExpressionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 89.
- **Decisions made:** Built `FacialAnimationTrack` as a pure time-indexed evaluator so dialogue lip-sync and emotion tracks scrub deterministically during both viewport preview and offline MP4 export.
- **Next recommended task:** Track 10 — Project 88: Character Movement (`CharacterLocomotion`).
- **Overall task status:** COMPLETED (129 / 136 projects completed, 94.9%).

### Session ID: SESSION-31-12-2026-056

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (88)
- **Project name:** Character Movement (`CharacterLocomotion`)
- **Task assigned:** Implement `CharacterLocomotion` for 3D waypoint path-following, yaw-toward-velocity steering, ground height clamping, and `Idle`/`Walk`/`Sprint` state transitions.
- **Files created:**
  - `c:\FrameFlow\src\Animation\CharacterLocomotion.hpp` & `src\Animation\CharacterLocomotion.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CharacterLocomotion.cpp` to `FrameFlowAnimation`)
  - `c:\FrameFlow\tests\CharacterInteractionTests.cpp` (added waypoint locomotion & state transition assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CharacterLocomotion`: `SetWaypoints`, `SetSpeed`, `SetGroundY`, `Update`, `GetState`, `HasReachedEnd`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.71s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites (including updated `CharacterInteractionTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 88.
- **Decisions made:** Decoupled `CharacterLocomotion` from specific character rig classes so it drives any `SceneObject` root (BlockHero, CartoonHero, or imported GLTF characters).
- **Next recommended task:** Track 10 — Project 87: Pose Editor (`PoseLibrary`).
- **Overall task status:** COMPLETED (130 / 136 projects completed, 95.6%).

### Session ID: SESSION-31-12-2026-057

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (87)
- **Project name:** Pose Editor (`PoseLibrary`)
- **Task assigned:** Implement `PoseLibrary` for saving, mirroring (`Left`<->`Right`), applying, and keyframing named character poses, verified via `SkeletonTests`.
- **Files created:**
  - `c:\FrameFlow\src\Animation\PoseLibrary.hpp` & `src\Animation\PoseLibrary.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `PoseLibrary.cpp` to `FrameFlowAnimation`)
  - `c:\FrameFlow\tests\SkeletonTests.cpp` (added `PoseLibrary` save/mirror/apply/keyframe assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `PoseLibrary`: `SavePose`, `FindPose`, `MirrorLeftRight`, `ApplyPoseToScene`, `KeyframePose`, and presets (`Idle`, `Wave`, `CombatReady`, `Crouch`).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.69s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites (including updated `SkeletonTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 87.
- **Decisions made:** Mirrored poses by swapping `"Left"`/`"Right"` prefixes and negating Y/Z Euler angles so poses transfer cleanly across symmetric rigs.
- **Next recommended task:** Track 13 — Project 109 & 110: Advanced Lighting & Atmospheric Effects.
- **Overall task status:** COMPLETED (131 / 136 projects completed, 96.3%).

### Session ID: SESSION-31-12-2026-058

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 13 (109, 110)
- **Project name:** Advanced Lighting & Atmospheric Effects
- **Task assigned:** Implement screen-space radial God-Rays and height-layered atmospheric fog in the renderer and expose controls in the Blender-style `EditorUI`.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Renderer\Renderer.hpp` (`fogHeightFalloff`, `godRaysEnabled`, `godRayIntensity` in `RenderEnvironmentSettings`)
  - `c:\FrameFlow\src\Renderer\Renderer.cpp` (`uFogHeightFalloff` in `kLitFragmentShader`, 8-tap radial God-Rays in `kPostFragmentShader`, uniform uploads in `BindLitPassUniforms` / `ApplyPostProcess`)
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (`Fog Height Falloff` in `Properties -> World`, `God Rays (Light Shafts)` and `God Ray Intensity` in `Properties -> Render`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Height-attenuated atmospheric fog (`exp(-max(vWorldPos.y, 0.0) * uFogHeightFalloff)`) blending smoothly with distance fog.
  - 8-tap screen-space radial God-Rays pass in `kPostFragmentShader` driven by projected directional sunlight position and sky/bright-pixel sampling, keeping GPU cost minimal for the RTX 3050 4 GB VRAM target.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.89s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Projects 109 & 110.
- **Decisions made:** Used an 8-tap post-process radial light-shaft approximation with height-attenuated fog in the existing HDR pipeline instead of heavy volumetric froxel grids to stay well within the 4 GB VRAM budget.
- **Next recommended task:** Track 9 — Project 75: Chunk Management (`VoxelChunkManager`).
- **Overall task status:** COMPLETED (133 / 136 projects completed, 97.8%).

### Session ID: SESSION-31-12-2026-059

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 9 (75)
- **Project name:** Chunk Management (`VoxelChunkManager`)
- **Task assigned:** Implement LRU/radius-streamed `VoxelChunkManager` with dirty-chunk remeshing and memory budget cap, verified via `ProceduralTests`.
- **Files created:**
  - `c:\FrameFlow\src\Procedural\VoxelChunkManager.hpp` & `src\Procedural\VoxelChunkManager.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `VoxelChunkManager.cpp` to `FrameFlowProcedural`)
  - `c:\FrameFlow\tests\ProceduralTests.cpp` (added `VoxelChunkManager` streaming, negative-coord, dirty remesh, LRU eviction, and memory footprint tests)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `VoxelChunkManager`: `UpdateFocus`, `SetBlockWorld`, `GetBlockWorld`, `RebuildDirtyChunks`, `GetChunk`, `EvictToBudget`, `EstimatedMemoryBytes`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` (zero warnings, zero errors)
  - `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` tests passed in 1.57s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites (including updated `ProceduralTests`) + live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None for Project 75.
- **Decisions made:** Used deterministic LRU + squared-distance eviction order so active focus chunks remain resident within `maxCachedChunks_`.
- **Next recommended task:** Track 10 — Project 83: Character System (`CharacterEntity`).
- **Overall task status:** COMPLETED (134 / 136 projects completed, 98.5%).

### Session ID: SESSION-31-12-2026-060

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 10 (83)
- **Project name:** Character System (`CharacterEntity`)
- **Task assigned:** Implement high-level `CharacterEntity` uniting scene root, named parts, `Skeleton`, `AnimationController`, `FacialExpressionController`, `PoseLibrary`, and `CharacterLocomotion`, and verify both Debug and Release builds.
- **Files created:**
  - `c:\FrameFlow\src\Animation\CharacterEntity.hpp` & `src\Animation\CharacterEntity.cpp`
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (added `CharacterEntity.cpp` to `FrameFlowAnimation`)
  - `c:\FrameFlow\tests\SkeletonTests.cpp` (added `CharacterEntity` part lookup, preset pose, expression blending, and waypoint locomotion assertions)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - `CharacterEntity`: `Initialize`, `RegisterPart`, `FindPart`, `ApplyPresetPose`, `SetExpression`, `SetWaypoints`, `Update`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` + `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` passed in 1.41s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
  - `cmake --build "c:\FrameFlow\build_release"` + `ctest --test-dir "c:\FrameFlow\build_release" --output-on-failure` (`32/32` passed in 1.97s)
- **Build result:** Success in both Debug and Release.
- **Tests performed:** `32/32` Debug CTest suites, `32/32` Release CTest suites, and live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32` in both Debug and Release, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Only Project 28 (`Main Editor Layout`) remains `IN PROGRESS` (Blender-style fixed split-pane layout is implemented; `ImGuiConfigFlags_DockingEnable` requires switching `external/imgui` from `master` to `docking` branch).
- **Decisions made:** Kept `CharacterEntity` non-owning of `SceneObject`s (`rootId_` + `partIds_`) to match FRAMEFLOW's flat scene-ID architecture and avoid dangling pointers.
- **Next recommended task:** Track 4 — Project 28: Main Editor Layout (optional `external/imgui` docking branch upgrade).
- **Overall task status:** COMPLETED (135 / 136 projects completed, 99.3%).

### Session ID: SESSION-31-12-2026-061

- **Date:** 31-12-2026
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (28)
- **Project name:** Main Editor Layout (Connected Blender-Style Seam Splitters)
- **Task assigned:** Replace independent per-window resize/move controls with connected Blender-style seam splitters so dragging any shared edge simultaneously shrinks one panel and grows the adjacent panel.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` (added `mainSplitRatio`, `timelineSplitRatio`, `outlinerSplitRatio` to `EditorState`)
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (added `DrawConnectedSplitter`, `kDockedPaneFlags` on `3D Viewport`, `Timeline`, `Outliner`, and `Properties`, proportional resize/visibility clamping, and Blender Blue seam hover highlight)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:**
  - Locked the 4 docked workspace panels (`3D Viewport`, `Timeline`, `Outliner`, `Properties`) flush with `ImGuiCond_Always` and `kDockedPaneFlags` (`NoMove | NoResize | NoCollapse`).
  - Added 3 connected seam splitters (`##MainVertSplitter`, `##TimelineHorizSplitter`, `##OutlinerHorizSplitter`) with `ResizeEW`/`ResizeNS` cursors and 2 px Blender Blue highlight lines on hover/drag.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` + `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` passed in 1.27s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
  - `cmake --build "c:\FrameFlow\build_release"`
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` Debug CTest suites + live `FRAMEFLOW.exe` launch/close check + Release rebuild.
- **Test results:** Passed (`100% tests passed out of 32`, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** Floating tear-off windows still require Dear ImGui `docking` branch (`Project 28`).
- **Decisions made:** Used normalized split ratios (`mainSplitRatio`, `timelineSplitRatio`, `outlinerSplitRatio`) + 6 px seam splitter windows so OS window resizes scale panels proportionally without gaps or overlaps.
- **Next recommended task:** Track 4 — Project 28: Main Editor Layout (optional `external/imgui` docking branch upgrade).
- **Overall task status:** COMPLETED (connected splitters verified; 135 / 136 projects completed, 99.3%).

### Session ID: SESSION-01-01-2027-062

- **Date:** 01-01-2027
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Track 4 (28)
- **Project name:** Main Editor Layout (Dear ImGui Docking Branch)
- **Task assigned:** Complete the final remaining roadmap project (`Project 28`) by upgrading `external/imgui` to the `docking` branch and wiring `ImGuiConfigFlags_DockingEnable` + `DockSpace` + `DockBuilder` Blender-style layout.
- **Files created / replaced:**
  - `c:\FrameFlow\external\imgui\*` (updated from `ocornut/imgui` `master` to `ocornut/imgui` `docking` branch)
- **Files modified:**
  - `c:\FrameFlow\src\Editor\EditorUI.hpp` (removed temporary manual split ratios)
  - `c:\FrameFlow\src\Editor\EditorUI.cpp` (enabled `ImGuiConfigFlags_DockingEnable`, added `<imgui_internal.h>` `DockBuilder` Blender-style default split layout inside `DockSpace`)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** `ocornut/imgui` `docking` branch vendored in `external/imgui`.
- **Features implemented:**
  - Full Dear ImGui Docking (`ImGuiConfigFlags_DockingEnable`) with native connected splitters on every shared border AND full drag/tear-off/tabbed re-docking.
  - `DockBuilder` automatic Blender-style layout (`3D Viewport` + `Timeline` left 75%, `Outliner` top-right 38%, `Properties` bottom-right 62%) on first launch, workspace switch, and `Reset Layout`.
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` + `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` passed in 4.99s)
  - Runtime launch & clean close of `c:\FrameFlow\build\bin\FRAMEFLOW.exe` (`Closed=True Exited=True ErrLen=0`)
  - `cmake --build "c:\FrameFlow\build_release"` + `ctest --test-dir "c:\FrameFlow\build_release" --output-on-failure` (`32/32` passed in 3.07s)
- **Build result:** Success in both Debug and Release (zero warnings, zero errors).
- **Tests performed:** `32/32` Debug CTest suites, `32/32` Release CTest suites, and live `FRAMEFLOW.exe` launch/close check.
- **Test results:** Passed (`100% tests passed out of 32` in both Debug and Release, `ErrLen=0`).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None — all 136 / 136 roadmap projects are `COMPLETED`.
- **Decisions made:** Adopted `ocornut/imgui` `docking` branch so users get both Blender-style connected splitters and full panel tear-off/re-docking.
- **Next recommended task:** All 136 roadmap projects completed! Future work can focus on user-directed polishing, content packs, or profiling.
- **Overall task status:** COMPLETED (136 / 136 projects completed, 100.0%).

### Session ID: SESSION-01-01-2027-063

- **Date:** 01-01-2027
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Post-Roadmap Polish
- **Project name:** Release Warning Cleanup
- **Task assigned:** Eliminate Release-mode (`-DNDEBUG`) unused-variable compiler warnings in unit tests and re-verify both Debug and Release builds.
- **Files created:** None
- **Files modified:**
  - `c:\FrameFlow\tests\BlockCharacterTests.cpp`
  - `c:\FrameFlow\tests\FacialExpressionTests.cpp`
  - `c:\FrameFlow\tests\DestructionTests.cpp`
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:** Zero-warning Release test compilation (`(void)` guards on assert-only locals).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` + `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` passed in 1.58s)
  - `cmake --build "c:\FrameFlow\build_release"` + `ctest --test-dir "c:\FrameFlow\build_release" --output-on-failure` (`32/32` passed in 1.41s)
- **Build result:** Success (zero warnings, zero errors in both Debug and Release).
- **Tests performed:** `32/32` Debug CTest suites + `32/32` Release CTest suites.
- **Test results:** Passed (`100% tests passed out of 32` in both Debug and Release).
- **Bugs discovered:** None.
- **Bugs fixed:** Release-mode `-Wunused-variable` / `-Wunused-but-set-variable` warnings in 3 test files.
- **Remaining issues:** None.
- **Decisions made:** Kept `assert()` checks intact for Debug while silencing `-DNDEBUG` unused-variable warnings cleanly.
- **Next recommended task:** Ready for user-directed features, content packs, or performance profiling.
- **Overall task status:** COMPLETED (136 / 136 projects completed, 100.0%).

### Session ID: SESSION-01-01-2027-064

- **Date:** 01-01-2027
- **AI provider:** Google
- **AI model/agent:** Antigravity Agent (Gemini)
- **Development environment:** Windows 11, Antigravity, MSYS2 UCRT64 (`c:\FrameFlow`)
- **Project number:** Showcase Test Video (`FRAMEFLOW_TEST_001`)
- **Project name:** The Beginning — FRAMEFLOW Cinematic Showcase
- **Task assigned:** Use the existing FRAMEFLOW engine to create, animate, save, render (450 frames @ 1920x1080, 30 FPS), and export `C:\Users\Rayan\Videos\test\1.mp4` + editable project `C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001`.
- **Files created:**
  - `C:\Users\Rayan\Videos\test\1.mp4` (5,665,092 bytes — 1920x1080, 30 FPS, 15.0s, 450 frames, H.264 + AAC)
  - `C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001\scene.ffscene.json` (3,838 bytes)
  - `C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001\project.ffproj.json` (1,904 bytes)
  - `C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001\ambient_pad.wav` (2,880,044 bytes)
- **Files modified:**
  - `c:\FrameFlow\CMakeLists.txt` (linked `FrameFlowAudio` to `FRAMEFLOW`)
  - `c:\FrameFlow\src\Core\Application.hpp` (added `exportShowcaseAndExit`, `showcaseOutputMp4`, `showcaseProjectDir` to `ApplicationConfig`)
  - `c:\FrameFlow\src\main.cpp` (added `--export-showcase` CLI flag support)
  - `c:\FrameFlow\src\Core\Application.cpp` (implemented `FRAMEFLOW_TEST_001` 15s scene, `AnimationClip` + `AnimationChannel<Vec3>` camera keyframes, 6 `Timeline` tracks, ambient pad synthesis, JSON project save, and 450-frame 1080p FFmpeg export)
  - `c:\FrameFlow\FRAMEFLOW_MASTER.md`
  - `c:\FrameFlow\INSTRUCTIONS.md`
- **Files deleted:** None
- **Libraries installed:** None.
- **Features implemented:** End-to-end 15-second 1080p30 showcase render & editable project export (`--export-showcase`).
- **Commands executed:**
  - `cmake --build "c:\FrameFlow\build"` + `ctest --test-dir "c:\FrameFlow\build" --output-on-failure` (`32/32` passed in 1.48s)
  - `c:\FrameFlow\build\bin\FRAMEFLOW.exe --export-showcase "C:\Users\Rayan\Videos\test\1.mp4" "C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001"` (`ExitCode=0`, 12s)
  - `ffprobe -v error -show_format -show_streams "C:\Users\Rayan\Videos\test\1.mp4"` (verified `h264`, `1920x1080`, `30/1` fps, `450` frames, `15.000000s`, `aac` stereo 48 kHz)
- **Build result:** Success (zero warnings, zero errors).
- **Tests performed:** `32/32` CTest suites + live `FRAMEFLOW.exe --export-showcase` 450-frame render + `ffprobe` + visual frame inspection.
- **Test results:** Passed (`100% tests passed out of 32`, `1.mp4` verified at `1920x1080`, `30 FPS`, `15.0s`, `450` frames).
- **Bugs discovered:** None.
- **Bugs fixed:** None.
- **Remaining issues:** None.
- **Decisions made:** Exposed `--export-showcase` on `FRAMEFLOW.exe` so offline showcase export runs through the exact `Application` + `Framebuffer` + `VideoExporter` pipeline while keeping interactive editor startup unchanged.
- **Next recommended task:** Ready for user-directed features, content packs, or performance profiling.
- **Overall task status:** COMPLETED (Test video `1.mp4` & editable project `FRAMEFLOW_TEST_001` verified).

---

## 10. TECHNICAL DECISION LOG

Future agents must **not** silently reverse architectural decisions recorded here. To propose a change, append a new decision referencing the superseded ID, with full justification, alternatives, and trade-offs.

### DEC-001: Native C++ Application Instead of Web/Browser Application
- **Date:** 29-12-2026
- **Topic:** Application runtime & primary language
- **Previous approach:** None (project inception)
- **Selected approach:** Native Windows application written in C++20 (upgradable to C++23 where beneficial and supported).
- **Reason:** Direct control over GPU memory (critical for 4 GB VRAM), native multi-threading, direct FFmpeg process/pipe integration, local filesystem caching, and low-overhead OpenGL rendering without browser sandbox or JS GC overhead.
- **Alternatives considered:** Browser/Electron + WebGL/WebGPU; C#/.NET; Python-only application.
- **Consequences:** Requires CMake/C++ toolchain management and explicit memory/resource safety, but unlocks full native performance and deterministic offline rendering.
- **Status:** Final

### DEC-002: OpenGL 4.5+ Rendering API Instead of WebGL / DirectX 12 / Vulkan
- **Date:** 29-12-2026
- **Topic:** Graphics API selection
- **Previous approach:** None (project inception)
- **Selected approach:** OpenGL 4.5 target (with vendored GLAD 2.0.8 generated for `gl:core=4.6` currently in `external/glad`).
- **Reason:** Strong balance between modern GPU capabilities (instancing, FBOs, compute/shaders if needed, bindless/DSA options) and manageable implementation complexity for an incrementally built 136-project engine.
- **Alternatives considered:** WebGL (too limited/browser-bound), Vulkan/DirectX 12 (excessive boilerplate delaying early tracks), OpenGL 3.3 (lacks useful modern 4.5 features).
- **Consequences:** Fast iteration in Tracks 1–5; note that vendored `external/glad` header targets 4.6 core—Project 2 should verify whether context creation requests 4.5 or 4.6 on the RTX 3050 driver (or regenerate GLAD for 4.5 if strict 4.5 matching is desired).
- **Status:** Final

### DEC-003: Dear ImGui (with Docking) for Native Editor Interface
- **Date:** 29-12-2026
- **Topic:** Editor GUI framework
- **Previous approach:** None (project inception)
- **Selected approach:** Dear ImGui (docking-enabled `v1.93.2 WIP` observed in `external/imgui/`) integrated via GLFW + OpenGL backends.
- **Reason:** Lightweight, immediate-mode C++ UI with docking support, zero external runtime bloat, and effortless integration with OpenGL viewport framebuffers.
- **Alternatives considered:** Qt (heavy build/licensing overhead), Win32 native controls (slow to iterate for custom timelines/node graphs), Web UI overlay.
- **Consequences:** Fast editor iteration in Track 4 and Track 7; custom timeline and node-graph widgets will be authored in ImGui draw lists.
- **Status:** Final

### DEC-004: CMake as the Project Build System
- **Date:** 29-12-2026
- **Topic:** Build orchestration
- **Previous approach:** None (project inception)
- **Selected approach:** CMake supporting VS Code-compatible workflows and Windows C++ toolchains (MSYS2 UCRT64 `g++`/`ninja` observed on PATH; MSVC compatible if configured cleanly).
- **Reason:** Standard C++ ecosystem support for vendored libraries (`external/`), `FetchContent` or `find_package`, and multi-IDE compatibility.
- **Alternatives considered:** Visual Studio `.sln` only (less portable across toolchains), Meson, custom Makefiles.
- **Consequences:** Requires maintaining clean, modular `CMakeLists.txt` files without hardcoding compiler-specific paths.
- **Status:** Final

### DEC-005: JSON (nlohmann/json) for Project and Story Serialization
- **Date:** 29-12-2026
- **Topic:** Editable project and story serialization format
- **Previous approach:** None (project inception)
- **Selected approach:** `nlohmann/json` for human-readable, diffable, schema-versioned scene, project, and AI story files (paired with external/binary assets for large meshes/textures/audio).
- **Reason:** Aligns with editable-project philosophy, easy inspection/debugging by both users and AI agents, and seamless integration with C++ structs.
- **Alternatives considered:** Binary-only custom format (not human/AI-inspectable), XML (verbose), YAML.
- **Consequences:** Large procedural arrays (like dense voxel chunks) should reference binary/compressed sidecar data or seed+delta representations rather than bloating JSON files.
- **Status:** Final

### DEC-006: Editable Project Separation & Selective Regeneration Architecture
- **Date:** 29-12-2026
- **Topic:** Non-destructive project model
- **Previous approach:** None (project inception)
- **Selected approach:** Strict separation of Scene, Animation, Audio, Rendering, and Export data, coupled with future dependency-based selective regeneration.
- **Reason:** Core product identity—users must be able to tweak any object, camera, keyframe, or audio clip without regenerating the entire video.
- **Alternatives considered:** Destructive procedural baking or direct-to-MP4 streaming without retained project state.
- **Consequences:** All procedural and AI generators (Tracks 9, 11, 14, 15) must emit standard editable scene/animation/timeline data rather than opaque one-off outputs.
- **Status:** Final

### DEC-007: Hardware-Constrained Optimization Baseline (RTX 3050 4 GB VRAM / 16 GB RAM)
- **Date:** 29-12-2026
- **Topic:** Resource budgets and rendering strategy
- **Previous approach:** None (project inception)
- **Selected approach:** Design all rendering, voxel, particle, texture, and caching subsystems around strict 4 GB VRAM and 16 GB RAM constraints (instancing, batching, culling, mip/resolution budgets, offline frame stepping for ultra-heavy passes).
- **Reason:** Matches actual development and target laptop hardware (ASUS TUF F15, Intel Core i5 11th Gen, RTX 3050 Laptop 4 GB VRAM, 16 GB RAM).
- **Alternatives considered:** Targeting high-VRAM real-time path tracing or unbudgeted 4K textures.
- **Consequences:** Keeps interactive viewport fast and prevents OOM crashes on realistic/city/voxel scenes.
- **Status:** Final

### DEC-008: Standardize Document Date Format to DD-MM-YYYY
- **Date:** 29-12-2026
- **Topic:** Documentation date formatting standard
- **Previous approach:** ISO `YYYY-MM-DD` date format
- **Selected approach:** `DD-MM-YYYY` date format across `FRAMEFLOW_MASTER.md` metadata, logs, decisions, and issue entries.
- **Reason:** User explicitly requested changing the date format to `DD-MM-YYYY`.
- **Alternatives considered:** Keeping `YYYY-MM-DD`.
- **Consequences:** All future session logs, technical decisions, and issue entries must use `DD-MM-YYYY` (note: historical session ID `SESSION-2026-12-29-001` was preserved verbatim as an immutable identifier).
- **Status:** Final

### DEC-009: Use Existing MSYS2 UCRT64 `glfw3` and `GLFW_NO_API` for Project 1 Window Foundation
- **Date:** 29-12-2026
- **Topic:** Dependency resolution and window API scope for Track 1 Project 1
- **Previous approach:** GLFW status was `Planned` (pending verification of MSYS2 vs vendoring).
- **Selected approach:** Use the pre-installed MSYS2 UCRT64 `glfw3` CMake package (`find_package(glfw3 CONFIG REQUIRED)` linking `glfw`) and create the Project 1 window with `GLFW_CLIENT_API = GLFW_NO_API`.
- **Reason:** Avoids redundant vendoring/rebuilding of GLFW (`C:\msys64\ucrt64\lib\cmake\glfw3` already exists), avoids introducing package managers like `vcpkg`, and respects Project 1 scope by deferring OpenGL context creation and GLAD loading to Project 2.
- **Alternatives considered:** Vendoring GLFW source into `external/glfw` or initializing an unused default OpenGL context in Project 1.
- **Consequences:** Clean, fast builds in MSYS2 UCRT64; runtime depends on `glfw3.dll`, `libstdc++-6.dll`, and `libgcc_s_seh-1.dll` being available on `PATH` (which is true in the user's UCRT64/Windows terminal environment). Switching to static linking or DLL copying for distribution can be added in CMake later if needed.
- **Status:** Final

### DEC-010: Three-Tier Documentation Architecture (`FRAMEFLOW_MASTER.md`, `README.md`, `INSTRUCTIONS.md`)
- **Date:** 29-12-2026
- **Topic:** Long-term project documentation structure
- **Previous approach:** Only `FRAMEFLOW_MASTER.md` existed; `README.md` and `INSTRUCTIONS.md` were planned/requested.
- **Selected approach:** Maintain three clearly scoped root documents: `FRAMEFLOW_MASTER.md` (authoritative architecture, roadmap, decisions, AI logs), `README.md` (concise landing page and quickstart), and `INSTRUCTIONS.md` (beginner-friendly current-milestone build/run/status guide), adding `docs/` specifications only as corresponding subsystems are built.
- **Reason:** Separates human/beginner onboarding from AI continuity and deep engineering history while minimizing duplication.
- **Alternatives considered:** Merging `INSTRUCTIONS.md` into `README.md` or splitting `FRAMEFLOW_MASTER.md` prematurely into many sparse files.
- **Consequences:** Clear single source of truth per concern; agents must update `FRAMEFLOW_MASTER.md` and `INSTRUCTIONS.md` at session end while keeping `README.md` light.
- **Status:** Final

### DEC-011: Zero Memory & Resource Leak Discipline (RAII Ownership Policy)
- **Date:** 29-12-2026
- **Topic:** Memory and GPU/OS resource lifetime management
- **Previous approach:** General hardware memory awareness noted in `DEC-007`, without a dedicated zero-leak mandate rule.
- **Selected approach:** Strictly enforce RAII and deterministic ownership across all C++ subsystems—no unmanaged raw owning `new`/`delete`, no leaked GPU handles (VAOs, VBOs, EBOs, FBOs, textures, shaders), and deterministic release of GLFW, audio, and FFmpeg resources on object destruction, scene reload, and app shutdown.
- **Reason:** Explicitly mandated by the user as critical for long-running video editing, multi-scene rendering, and 4 GB VRAM / 16 GB RAM stability.
- **Alternatives considered:** Manual ad-hoc cleanup or deferring leak fixes until Track 15.
- **Consequences:** Every new resource-owning class from Project 1 onward must implement RAII destructors (and delete or properly define copy/move semantics) and verify clean shutdown without leaks.
- **Status:** Final

### DEC-012: Accelerate Track 1 Projects 2–6 to Render First Triangle with RAII GPU Lifetime Ordering
- **Date:** 29-12-2026
- **Topic:** Roadmap execution order and OpenGL/GLAD integration details
- **Previous approach:** Executing Track 1 sequentially one project per turn (Project 2 next).
- **Selected approach:** Implement Projects 2–6 together cleanly (`Window` OpenGL 4.5 Core + GLAD, `Application` delta-time loop, `Shader` + `Renderer` RAII classes, and RGB triangle VAO/VBO) in response to the user's request to display a triangle before the next task. Use `GLFW_INCLUDE_NONE`, C+CXX CMake languages for `external/glad/src/gl.c`, and enforce destroying `Renderer` GPU resources before `Window` destroys the OpenGL context.
- **Reason:** Directly fulfills the user's request while keeping every subsystem modular and leak-free.
- **Alternatives considered:** Putting raw OpenGL triangle calls inside `main.cpp` or `Window.cpp` without modular `Shader`/`Renderer` classes.
- **Consequences:** Projects 2–6 are cleanly completed and verified; Project 7 (`3D Cube Renderer`) is now next.
- **Status:** Final

---

## 11. BUG AND ISSUE TRACKER

Use the table and entry format below for all discovered bugs, build failures, visual glitches, and unresolved technical issues. **Never mark an issue resolved without re-running verification.**

### Issue Entry Format
```markdown
- **Issue ID:** ISSUE-XXX
- **Date discovered:** DD-MM-YYYY
- **Description:**
- **Severity:** Low | Medium | High | Critical
- **Affected project:** Track X — Project Y
- **Reproduction steps:**
- **Current status:** OPEN | IN PROGRESS | RESOLVED | WONTFIX
- **Proposed solution:**
- **Resolution details:**
```

### Active Issues
*No engine code bugs recorded yet (implementation has not started).*

*(Note: Missing third-party libraries such as GLFW, GLM, Assimp, nlohmann/json, and OpenAL Soft are tracked as planned dependencies in [Section 4](#4-technology-stack) and will be acquired as their respective tracks begin.)*

---

## 12. DEVELOPMENT RULES FOR ALL AI AGENTS

Every future AI agent working on FRAMEFLOW must follow these rules strictly:

1. **Read `FRAMEFLOW_MASTER.md` before starting work.**
2. **Inspect the existing project structure before editing files.**
3. **Identify the current project and next task** from [CURRENT DEVELOPMENT STATE](#current-development-state).
4. **Work only on the assigned project** unless explicitly instructed otherwise by the user.
5. **Do not unnecessarily replace working code.**
6. **Do not rewrite entire systems to implement small features.**
7. **Preserve backward compatibility where practical** (especially serialized scene/project schemas).
8. **Follow the existing architecture** defined in Sections 5 and 6.
9. **Do not introduce unnecessary libraries** beyond the approved stack without documenting a proposal in Section 10.
10. **Consider the RTX 3050 4 GB VRAM and 16 GB RAM limitations** in every rendering, asset, and memory decision.
11. **Use C++ and OpenGL for the engine.**
12. **Keep the code modular and maintainable** (no single-file monoliths, no premature over-abstraction).
13. **Explain significant architectural changes** in the Technical Decision Log.
14. **Build and test actual implementations** using the local toolchain.
15. **Do not claim success without verification.**
16. **Do not mark projects `COMPLETED` based only on code generation**—they must compile, run, and pass verification criteria.
17. **Record bugs and limitations honestly** in Section 11.
18. **Update `FRAMEFLOW_MASTER.md` after every development session.**
19. **Preserve previous AI agent activity logs**—append only.
20. **Do not silently change the roadmap.** If a user instruction alters the roadmap, update Section 7 and log the change in Section 10.
21. **Do NOT introduce memory leaks or resource leaks (CRITICAL).** Always use RAII (`std::unique_ptr`, `std::vector`, custom RAII wrappers with non-copyable or properly moved ownership), avoid raw owning `new`/`delete`, and deterministically free all CPU memory, OpenGL GPU objects (VAOs, VBOs, EBOs, FBOs, textures, shaders), GLFW handles, audio buffers, and file/process handles on reload and shutdown.

---

## 13. MANDATORY END-OF-SESSION UPDATE PROTOCOL

Whenever an AI agent finishes a development session, it **MUST** update `FRAMEFLOW_MASTER.md` before finishing.

### End-of-Session Checklist
1. Update **CURRENT DEVELOPMENT STATE**.
2. Update the status of every affected project in **Section 7** and recalculate **Section 8 Master Progress Summary**.
3. Record which files were created, modified, or deleted.
4. Record which AI provider and model performed the work (if known; otherwise `UNKNOWN`).
5. Record the actual implementation details (never planned/intended work).
6. Record exact build commands and build/test results.
7. Record any unresolved bugs in **Section 11**.
8. Record any architectural decisions in **Section 10**.
9. Update overall project progress metrics accurately.
10. Identify the exact next project and next actionable task under `### NEXT TASK`.

### Actionable Next Task Standard
Do **not** write vague instructions like *"Continue development."* Always specify Track, Project, concrete task steps, and expected verifiable outcome.

If an agent has not completed a task, it must preserve `IN PROGRESS` or `BLOCKED` status rather than marking it `COMPLETED`.

If an agent is technically unable to edit `FRAMEFLOW_MASTER.md`, it must explicitly inform the user and provide the exact Markdown update block to be appended.

---

## 14. PROJECT FILE STRUCTURE

### Actual Current Disk Structure (Verified 29-12-2026)
```text
c:\FrameFlow\
├── FRAMEFLOW_MASTER.md        # Master source-of-truth project document
├── README.md                  # Concise overview and quickstart links
├── INSTRUCTIONS.md            # Beginner-friendly current build, run & status guide
├── CMakeLists.txt             # Top-level CMake configuration (C++20, Ninja, GLFW)
├── .gitignore                 # Ignores build/, binaries, IDE state, logs
├── src/
│   ├── main.cpp               # Application entry point
│   ├── Core/                  # App lifecycle, logging, math, core utilities
│   │   ├── Application.hpp    # Top-level application lifecycle interface
│   │   ├── Application.cpp    # Main loop & subsystem startup/shutdown
│   │   ├── Logger.hpp         # Centralized logging interface (Info/Warn/Error)
│   │   ├── Logger.cpp         # Thread-safe/clean stdout & stderr log formatting
│   │   ├── Math.hpp           # GLM-backed vector math types & helpers
│   │   └── Math.cpp           # Vector math implementations (Dot, Cross, Normalize, Lerp)
│   └── Platform/
│       ├── Window.hpp         # Native window & OpenGL 4.5/GLAD context interface
│       └── Window.cpp         # GLFW + GLAD initialization, events, swap, shutdown
│   └── Renderer/
│       ├── Shader.hpp         # RAII GLSL shader program wrapper
│       ├── Shader.cpp         # Shader compilation, linking, uniform helpers
│       ├── Renderer.hpp       # RAII OpenGL renderer interface
│       └── Renderer.cpp       # Viewport, frame clear, triangle VAO/VBO rendering
├── external\
│   ├── glad\                  # GLAD 2.0.8 OpenGL 4.6 Core loader (include/, src/)
│   ├── imgui\                 # Dear ImGui v1.93.2 WIP with docking & backends/
│   └── stb\                   # stb single-file C/C++ libraries (stb_image.h, etc.)
└── build\                     # Debug Ninja build output (gitignored; contains bin\FRAMEFLOW.exe)
```

### Intended Modular Project Structure
> *Create directories only as they become necessary for the active project. Do not pre-create empty directory trees or download/vendor all future dependencies prematurely.*

```text
FRAMEFLOW/
├── FRAMEFLOW_MASTER.md        # Central continuity, spec, roadmap, decision & activity log
├── README.md                  # Human-facing quickstart & build instructions
├── CMakeLists.txt             # Top-level CMake build configuration
├── .gitignore                 # Ignore build/, IDE caches, temp exports, local user configs
├── assets/                    # Sample/default textures, fonts, models, audio, style presets
├── config/                    # Default engine/editor configuration and layout presets
├── docs/                      # Design specs, shader conventions, file format schemas
├── external/                  # Vendored third-party libraries (glad, imgui, stb, etc.)
├── src/
│   ├── Core/                  # App lifecycle, logging, config, math wrappers, serialization
│   ├── Platform/              # Windowing (GLFW), input polling, OS file/process utilities
│   ├── Renderer/              # OpenGL renderer, shaders, FBOs, shadows, post-FX, instancing
│   ├── Scene/                 # Scene graph, objects, components, transforms, lights, cameras
│   ├── Assets/                # Asset registry, model/texture importers, caching
│   ├── Animation/             # Keyframes, curves, tracks, skeletons, rigging, retargeting
│   ├── Editor/                # Dear ImGui dockspace, panels, gizmos, timeline UI, undo/redo
│   ├── Audio/                 # OpenAL Soft mixer, SFX, voiceover, automation curves
│   ├── Video/                 # Offline frame renderer, frame cache, FFmpeg MP4 export
│   ├── Procedural/            # Seeded noise, voxels, chunks, terrain, vegetation, cities
│   └── AI/                    # Story structure, scene/camera planners, Story JSON, assistants
├── shaders/                   # GLSL vertex, fragment, and compute/post-processing shaders
├── tests/                     # Unit and integration tests (math, serialization, animation, etc.)
├── tools/                     # Helper scripts, asset converters, profiling utilities
└── build/                     # Out-of-source CMake build directory (gitignored)
```

---

## 15. DEVELOPMENT PHILOSOPHY

- **Build our own engine using C++ and OpenGL.**
- **Use existing libraries where they provide useful foundations** (GLFW, GLAD, GLM, Dear ImGui, Assimp, nlohmann/json, OpenAL Soft, FFmpeg, stb).
- **Maintain full creative control over scenes.**
- **Preserve editable project data** across every generation, edit, and export cycle.
- **Support selective regeneration** to avoid wasting time and compute on unchanged elements.
- **Prioritize working features over theoretical architecture.**
- **Keep the codebase modular** with clear subsystem boundaries.
- **Optimize for available hardware** (ASUS TUF F15, Core i5 11th Gen, RTX 3050 4 GB VRAM, 16 GB RAM).
- **Zero memory and resource leaks** via strict C++ RAII ownership and deterministic GPU/OS cleanup.
- **Build one project at a time** following the 136-project roadmap.
- **Test before moving forward**—never build on unverified assumptions.
- **Keep the final vision in mind without overengineering early stages.**

---

## 16. IMPORTANT DOCUMENT MAINTENANCE RULES

`FRAMEFLOW_MASTER.md` is the central continuity document for FRAMEFLOW. When updating it:

- Never remove completed project history.
- Never erase previous AI agent activity logs.
- Never silently change project numbers or roadmap order.
- Never invent build outputs or test results.
- Never mark unverified work as `COMPLETED`.
- Never overwrite technical decisions without documenting a superseding decision.
- Keep the roadmap and progress summary synchronized with actual development.
- Use dates strictly in `DD-MM-YYYY` format.
- Keep the current task in `CURRENT DEVELOPMENT STATE` clear and immediately actionable.
- Keep formatting clean, scannable, and well-organized so any newly spawned AI agent can onboard from this file alone—while still inspecting actual source files before editing code.

---

## 17. DOCUMENTATION ARCHITECTURE EVALUATION

Recorded during Track 1 — Project 1 (29-12-2026) in response to the user's documentation architecture review questions:

### 1. Is separating `FRAMEFLOW_MASTER.md` and `README.md` appropriate for a long-term C++ engine project?
**Yes.** A long-term engine spanning 136 projects across rendering, animation, procedural generation, audio, export, and AI needs a dedicated internal engineering ledger (`FRAMEFLOW_MASTER.md`) separate from a concise public/repository front page (`README.md`). Mixing 136 roadmap rows, technical decisions, bug trackers, and multi-session AI logs into `README.md` would make `README.md` unreadable for quick setup.

### 2. Should `INSTRUCTIONS.md` be maintained separately from `README.md`?
**Yes, for FRAMEFLOW's workflow.** `README.md` should stay short, stable, and high-level (project vision, prerequisites, quick commands, links), whereas `INSTRUCTIONS.md` acts as a living, beginner-friendly companion tuned to the *exact current milestone* (what was just built, exact run expectations, current limitations, and next project). Keeping them separate prevents `README.md` from bloating with tutorial prose while giving the user a dedicated plain-English checkpoint after every session.

### 3. Is any important documentation file missing?
Not needed immediately at Project 1, but as FRAMEFLOW grows, three focused documents in `docs/` will become valuable:
- `docs/PROJECT_SCHEMA.md` *(needed later, Track 3 Project 26 & Track 14 Project 125)*: Exact JSON format specification for scenes, timelines, and Story JSON.
- `docs/RENDER_PIPELINE.md` *(needed later, Track 5 Project 37)*: Render pass ordering, FBO attachment formats, style shader contracts (Minecraft / Anime / Cartoon / Realistic), and 4 GB VRAM memory budgets.
- `CHANGELOG.md` *(needed later, Track 8 / Track 15)*: User-facing release notes once exportable builds exist.
- Avoid creating separate `AGENT_RULES.md` or `ROADMAP.md` duplicates now—those rules live canonically in `FRAMEFLOW_MASTER.md`.

### 4. Could the documentation become unnecessarily duplicated?
**Yes, if boundaries are not enforced.** The biggest duplication risk is copying dependency tables, build instructions, and progress summaries across all three root files. To prevent drift:
- **`FRAMEFLOW_MASTER.md`** owns architecture, full stack verification, roadmap/status, decisions, bugs, and AI logs.
- **`INSTRUCTIONS.md`** owns beginner-friendly explanations of the current build/run workflow and current milestone expectations.
- **`README.md`** stays minimal (summary + quick 3-line build/run + links to the other two files).

### 5. Recommended Documentation Structure as FRAMEFLOW Grows
Keep the root clean (`FRAMEFLOW_MASTER.md`, `README.md`, `INSTRUCTIONS.md`) and introduce `docs/` files *just in time* when subsystems become non-trivial (schemas, shader conventions, user manual). If `FRAMEFLOW_MASTER.md` grows very large in later tracks (e.g., dozens of sessions), older closed session logs can be moved to `docs/session_archive/` with an explicit link from Section 9—never deleted—keeping `FRAMEFLOW_MASTER.md` fast for future AI agents to read.

### 6. How to Ensure Any Future AI Agent Continues Without Losing Context
1. Keep **CURRENT DEVELOPMENT STATE** and **NEXT TASK** right at the top of `FRAMEFLOW_MASTER.md` (no hunting through 900 lines to find what comes next).
2. Enforce the strict **Technology Stack** status rule (`Planned` vs `Installed / On Disk` vs `Integrated` vs `Tested`) so agents never assume unintegrated code works.
3. Record exact CLI verification commands, file paths, and DLL/toolchain findings in every `SESSION-*` entry and every architectural shift in `DEC-*`.
4. Keep `CMakeLists.txt` and `src/` modular so reading the file tree + `FRAMEFLOW_MASTER.md` gives immediate alignment across any AI model or provider.
