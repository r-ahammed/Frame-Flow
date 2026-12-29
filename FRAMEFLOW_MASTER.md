# FRAMEFLOW_MASTER.md — FRAMEFLOW Project Master Documentation

> **PERMANENT SOURCE OF TRUTH**
> Every AI coding agent (regardless of provider, model, or environment) MUST read this document before starting any work on **FRAMEFLOW**, and MUST update this document before ending every development session.

**Document Version:** 1.1.0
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

- **Current track:** Track 1 — Engine Foundation
- **Current project:** Project 2 — OpenGL Window (ready to start upon user confirmation)
- **Current task:** Track 1 — Project 1 (`FRAMEFLOW Application`) is complete and verified; awaiting user confirmation before starting Project 2.
- **Engine implementation status:** Project 1 native C++20 application foundation implemented (`CMakeLists.txt`, `src/main.cpp`, `src/Core/Application.*`, `src/Platform/Window.*`), compiled in Debug and Release via CMake + Ninja + MSYS2 UCRT64 `g++`, and verified at runtime (native `FRAMEFLOW` window launches at 1280x720 and closes cleanly with exit code `0`). OpenGL context and GLAD are not yet integrated.
- **Last completed project:** Project 1 — FRAMEFLOW Application (29-12-2026)
- **Next project:** Project 2 — OpenGL Window

### NEXT TASK

**Track 1 — Project 2: OpenGL Window**

**Task:**
Integrate vendored GLAD (`external/glad/include`, `external/glad/src/gl.c`) into `CMakeLists.txt`, update `src/Platform/Window.cpp` to request an OpenGL 4.5+ Core Profile context instead of `GLFW_NO_API`, load OpenGL function pointers via `gladLoadGL(glfwGetProcAddress)`, clear the window background with a solid color each frame, swap buffers (`glfwSwapBuffers`), and update `glViewport` on framebuffer resize.

**Expected result:**
`FRAMEFLOW.exe` compiles and links with GLAD and OpenGL, opens a window backed by a valid OpenGL 4.5+ Core context, clears to a visible color without GL errors, resizes cleanly, and exits with code `0`.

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
| Graphics API | OpenGL 4.5 target | Hardware-accelerated rendering API | **Planned** | Target API; Project 1 uses `GLFW_NO_API`; OpenGL context creation begins in Project 2. |
| Shading Language | GLSL | Vertex, fragment, and post-process shaders | **Planned** | No shader files written yet. |
| Window & Input | GLFW | Native window creation, OpenGL context, input | **Tested** | MSYS2 UCRT64 `glfw3` (`find_package(glfw3 CONFIG REQUIRED)` linking `glfw` / `glfw3.dll`) integrated and verified at runtime. |
| GL Loader | GLAD | OpenGL function pointer loading | **Installed / On Disk** | `external/glad/` verified present (generated by glad 2.0.8 for `gl:core=4.6`, includes `glad/gl.h`, `KHR/khrplatform.h`, `src/gl.c`). Not yet compiled. |
| Math Library | GLM | Vectors, matrices, quaternions, projections | **Installed / On Disk** | Verified present in MSYS2 UCRT64 (`C:\msys64\ucrt64\include\glm\glm.hpp`). Not yet integrated into CMake. |
| Editor UI | Dear ImGui (with Docking) | Native editor panels, gizmos/menus, viewport host | **Installed / On Disk** | `external/imgui/` verified present (`v1.93.2 WIP`, `DockSpace` confirmed in `imgui.h`, `backends/` present). Not yet compiled. |
| Image / Utility | stb (`stb_image`, `stb_image_write`, etc.) | Texture loading, frame image writing, utilities | **Installed / On Disk** | `external/stb/` verified present on disk. Not yet integrated. |
| 3D Model Import | Assimp | Importing FBX/OBJ/glTF/etc. 3D assets & rigs | **Installed / On Disk** | Verified present in MSYS2 UCRT64 (`assimp-6.0`, `include\assimp\Importer.hpp`). Not yet integrated. |
| Interchange Format | glTF 2.0 | Primary 3D model and skeletal animation interchange | **Planned** | Format choice for asset pipeline. |
| JSON Serialization | nlohmann/json | Scene, project, story, and config serialization | **Planned** | Verified absent in `external/` and `C:\msys64\ucrt64\include\nlohmann\`; needed in Track 3 / Track 14. |
| Audio Playback | OpenAL Soft | Spatial/multi-channel audio playback & preview | **Installed / On Disk** | Verified present in MSYS2 UCRT64 (`lib\cmake\OpenAL`, `include\AL\al.h`). Not yet integrated. |
| Video & Audio Export | FFmpeg | Frame sequence encoding, muxing, MP4 export | **Installed / On Disk** | `C:\ffmpeg-9.1-essentials_build\bin\ffmpeg.exe` found on PATH; not yet integrated. |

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
| 2 | OpenGL Window | Initialize OpenGL and create a working rendering window. | NOT STARTED | Project 1, GLAD | GLFW creates OpenGL 4.5+ core context; GLAD loads GL functions; window clears with solid color and responds to close/resize. |
| 3 | Rendering Loop | Implement the application loop, delta time and frame management. | NOT STARTED | Project 2 | Stable main loop tracks delta time, handles window events, swaps buffers, and caps/reports frame timing cleanly. |
| 4 | OpenGL Renderer | Build the first rendering system. | NOT STARTED | Project 3 | Dedicated renderer module encapsulates GL state initialization, viewport updates, clear/draw lifecycle, and error checks. |
| 5 | Shader System | Create, compile and manage vertex and fragment shaders. | NOT STARTED | Project 4 | Shader class/manager loads GLSL vertex/fragment source, compiles/links with error logs, binds programs, and sets uniforms. |
| 6 | Triangle Renderer | Render the first triangle. | NOT STARTED | Project 5 | VAO/VBO created and rendered via custom shader to display a colored triangle in the viewport. |
| 7 | 3D Cube Renderer | Render a 3D cube with depth testing. | NOT STARTED | Project 6 | Depth testing (`GL_DEPTH_TEST`) enabled; indexed or vertex-buffered 3D cube renders cleanly without Z-fighting/clipping issues. |
| 8 | FRAMEFLOW Core Architecture | Organize the application into reusable engine modules. | NOT STARTED | Project 7 | Clean module separation (`Core`, `Platform`, `Renderer`), header/source layout, logging, and CMake target structure established. |

### TRACK 2 — MATHEMATICS AND 3D RENDERING

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 9 | Vector Mathematics | Integrate/wrap 2D, 3D, and 4D vector math operations using GLM. | NOT STARTED | Project 8, GLM | GLM integrated in CMake; vector types, dot/cross/normalize helpers, and math tests pass. |
| 10 | Matrix Mathematics | Implement 3x3 and 4x4 matrix and quaternion utilities for rendering. | NOT STARTED | Project 9 | Translation, rotation, scale, lookAt, perspective/orthographic projection helpers verified. |
| 11 | 3D Transformations | Apply model-view-projection matrices to 3D geometry. | NOT STARTED | Project 10 | Multiple 3D cubes/objects transform independently in 3D space with proper perspective projection. |
| 12 | Camera System | Implement a 3D camera abstraction with view and projection matrices. | NOT STARTED | Project 11 | Camera class supports position, orientation/target, FOV, aspect ratio, near/far planes, and matrix caching. |
| 13 | Camera Controls | Add interactive orbit and free-fly camera navigation via keyboard/mouse. | NOT STARTED | Project 12 | Smooth frame-rate-independent WASD/mouse navigation and orbit controls verified in viewport. |
| 14 | Mesh System | Create reusable Mesh and vertex layout abstractions (VAO/VBO/EBO). | NOT STARTED | Project 11 | Mesh class manages GPU buffers via RAII, supports indexed rendering and primitive builders (quad, cube, plane, sphere). |
| 15 | Texture System | Load, bind, and manage 2D textures with mipmaps and samplers. | NOT STARTED | Project 14, `stb_image` | Textures load from disk via `stb_image`, upload to OpenGL, bind to texture units, and release GPU memory cleanly. |
| 16 | Lighting Foundation | Implement basic Phong/Blinn-Phong directional and point lighting in GLSL. | NOT STARTED | Project 14 | Scenes render with ambient, diffuse, and specular lighting using surface normals. |
| 17 | Material System | Introduce Material definitions pairing shaders, textures, and surface properties. | NOT STARTED | Project 15, Project 16 | Materials bind shader + textures + scalar/color parameters cleanly per draw call. |

### TRACK 3 — SCENE MANAGEMENT ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 18 | Scene System | Create a Scene container holding objects, lights, and active camera. | NOT STARTED | Project 17 | Scene class manages lifecycle, update, and render traversal of scene contents. |
| 19 | Game Object System | Implement scene objects/entities with unique IDs, names, and component data. | NOT STARTED | Project 18 | Objects can be created, queried by ID/name, enabled/disabled, and destroyed safely. |
| 20 | Transform Component | Implement local/world position, rotation, scale, and dirty matrix updates. | NOT STARTED | Project 19 | Local transforms compose into world matrices; hierarchical parent-child transform updates verified. |
| 21 | Scene Hierarchy | Support parent-child relationships between scene objects. | NOT STARTED | Project 20 | Reparenting preserves or updates transforms deterministically; recursive destruction/traversal works without cycles. |
| 22 | Object Selection | Implement viewport object picking (raycasting or ID framebuffer). | NOT STARTED | Project 21 | Clicking an object in the 3D viewport accurately selects it and exposes its ID. |
| 23 | Object Manipulation | Allow programmatic and interactive editing of object transforms and properties. | NOT STARTED | Project 22 | Selected object's position, rotation, and scale can be modified live in the scene. |
| 24 | Transform Gizmos | Render interactive 3D translate/rotate/scale gizmos for selected objects. | NOT STARTED | Project 23 | Users can drag X/Y/Z axes/handles in 3D space to translate, rotate, and scale selected objects. |
| 25 | Object Management | Support duplicating, deleting, grouping, and renaming scene objects safely. | NOT STARTED | Project 21 | CRUD operations on scene objects update hierarchy and selection without dangling pointers. |
| 26 | Scene Serialization | Save and load complete scenes to/from structured JSON files. | NOT STARTED | Project 25, nlohmann/json | Scene graph, transforms, materials, lights, and cameras round-trip to JSON without data loss. |

### TRACK 4 — FRAMEFLOW EDITOR INTERFACE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 27 | Editor Foundation | Integrate Dear ImGui with GLFW and OpenGL 3/4 backends. | NOT STARTED | Project 8, Dear ImGui | ImGui renders cleanly over/around OpenGL frame; input routing respects UI capture flags. |
| 28 | Main Editor Layout | Enable ImGui Docking and build the main dockspace, menu bar, and status bar. | NOT STARTED | Project 27 | Multi-panel dockspace with File/Edit/View/Render menus operates smoothly. |
| 29 | 3D Viewport Panel | Render the 3D scene into an offscreen FBO and display it inside an ImGui panel. | NOT STARTED | Project 28, Project 18 | Viewport resizes dynamically with panel size; camera controls and gizmos operate inside viewport bounds. |
| 30 | Scene Hierarchy Panel | Display and manage the hierarchical tree of scene objects. | NOT STARTED | Project 29, Project 21 | Tree view shows parent-child nodes, supports selection, drag-drop reparenting, rename, and delete. |
| 31 | Properties Inspector | Inspect and edit properties of the currently selected object/light/camera/material. | NOT STARTED | Project 30 | Live UI widgets edit transform, material, light, and camera values with immediate viewport feedback. |
| 32 | Asset Browser | Browse project folders for models, textures, materials, audio, and scenes. | NOT STARTED | Project 28 | Directory browser lists assets, filters by type, and supports drag-drop or click-to-assign. |
| 33 | Object Creation Menu | Add menus/actions to spawn primitives, lights, cameras, and imported assets. | NOT STARTED | Project 30, Project 32 | Users can spawn cubes, planes, spheres, lights, and cameras directly into the active scene. |
| 34 | Editor Controls | Add play/pause/stop mode, grid/axis overlays, snapping, and editor shortcuts. | NOT STARTED | Project 29, Project 24 | Editor viewport overlays, transform snapping, and keyboard shortcuts work reliably. |
| 35 | Editor Layout Management | Save/restore dock layouts and custom workspace presets. | NOT STARTED | Project 28 | User layout persists across restarts (`imgui.ini` / config) with reset-to-default option. |

### TRACK 5 — ADVANCED RENDERING ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 36 | Framebuffer System | Build a reusable Framebuffer (FBO) abstraction with color/depth/stencil attachments. | NOT STARTED | Project 29 | FBO manager creates, resizes, validates completeness, and cleans up multi-attachment render targets. |
| 37 | Multi-Pass Rendering | Structure the renderer into explicit ordered render passes (shadow, geometry, post). | NOT STARTED | Project 36 | Render pipeline executes modular passes cleanly without leaking GL state across passes. |
| 38 | Shadow Mapping | Implement directional (and optional spot/point) shadow mapping with PCF filtering. | NOT STARTED | Project 37 | Objects cast and receive crisp, bias-tuned shadows within a bounded VRAM shadow-map budget. |
| 39 | Normal Mapping | Support tangent-space normal maps in shaders and mesh vertex layouts. | NOT STARTED | Project 17, Project 37 | Meshes with normal maps display surface micro-detail under dynamic lighting. |
| 40 | Post-Processing | Add screen-space full-screen quad post-processing pipeline (tone mapping, vignette, color grading). | NOT STARTED | Project 37 | Modular post-process stack processes HDR/LDR scene buffer before display/export. |
| 41 | Bloom Effects | Implement bright-pass threshold, downsampled Gaussian blur mip chain, and additive bloom. | NOT STARTED | Project 40 | Emissive/bright regions produce smooth configurable bloom without excessive VRAM usage. |
| 42 | Fog and Atmospheric Rendering | Add distance/height fog and basic sky/atmosphere shaders. | NOT STARTED | Project 37 | Scenes support configurable fog density/color and procedural sky gradient/skybox. |
| 43 | HDR Rendering | Render scenes into floating-point HDR framebuffers with exposure and ACES/Reinhard tone mapping. | NOT STARTED | Project 36, Project 40 | High-intensity lights preserve highlight detail and map cleanly to 8-bit display output. |
| 44 | Instanced Rendering | Support hardware instanced draw calls (`glDrawElementsInstanced`) for repeated geometry. | NOT STARTED | Project 14, Project 37 | Thousands of identical meshes (blocks, grass, props) render in minimal draw calls at interactive FPS on RTX 3050. |
| 45 | Renderer Optimization | Implement frustum culling, state sorting, draw-call batching, and GPU memory profiling. | NOT STARTED | Project 44 | Measurable reduction in draw calls, state switches, and VRAM footprint verified with scene benchmarks. |

### TRACK 6 — ANIMATION ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 46 | Animation Foundation | Design core animation data structures (clips, channels, evaluation time, playback state). | NOT STARTED | Project 20 | Animation data model cleanly separates clip definitions from runtime playback instances. |
| 47 | Keyframe System | Implement typed keyframes with timestamps, values, and tangent/easing metadata. | NOT STARTED | Project 46 | Keyframes can be inserted, moved, edited, and deleted in sorted timestamp order. |
| 48 | Position Animation | Animate 3D object/camera translation via position keyframe channels. | NOT STARTED | Project 47 | Objects move smoothly along keyframed paths when scrubbing or playing time. |
| 49 | Rotation Animation | Animate 3D orientation using quaternion SLERP/NLERP and Euler-safe keyframing. | NOT STARTED | Project 47 | Rotations interpolate smoothly without gimbal-lock artifacts. |
| 50 | Scale Animation | Animate object scale channels across time. | NOT STARTED | Project 47 | Objects squash, stretch, and scale accurately over keyframed durations. |
| 51 | Interpolation System | Support constant (step), linear, ease-in/out, and cubic Bezier/Hermite interpolation. | NOT STARTED | Project 47 | All interpolation modes evaluate deterministically for any arbitrary timestamp $t$. |
| 52 | Animation Tracks | Organize multiple property channels into reusable, serializable animation tracks. | NOT STARTED | Project 48, 49, 50, 51 | Tracks bind to target objects/properties and serialize cleanly to project JSON. |
| 53 | Animation Controller | Manage playback states (play, pause, loop, speed, blending/layering) across tracks. | NOT STARTED | Project 52 | Controller drives multiple tracks concurrently in real-time and offline stepped mode. |
| 54 | Animation Preview | Preview animations directly in the 3D viewport with scrubbing and curve/keyframe feedback. | NOT STARTED | Project 53, Project 29 | Users can scrub time and inspect animated object/camera motion live in the editor. |

### TRACK 7 — TIMELINE AND VIDEO EDITOR

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 55 | Timeline Foundation | Build the core Timeline data model and Dear ImGui timeline panel (ruler, playhead, zoom/pan). | NOT STARTED | Project 28, Project 53 | Timeline panel renders time ruler, movable playhead, and zoomable time range. |
| 56 | Scene Clips | Represent scene/camera segments as editable clips on timeline tracks. | NOT STARTED | Project 55 | Clips can be placed, selected, moved, and linked to scene/camera ranges. |
| 57 | Clip Trimming | Implement non-destructive in/out trimming, splitting, and edge-dragging on clips. | NOT STARTED | Project 56 | Trimming/splitting clips adjusts playback ranges without deleting underlying scene/animation data. |
| 58 | Timeline Navigation | Add playhead scrubbing, frame-stepping, markers, loop regions, and timecode display. | NOT STARTED | Project 55 | Exact frame/timecode navigation works smoothly with keyboard and mouse. |
| 59 | Multi-Track Timeline | Support multiple stacked video/scene, animation, and audio tracks with mute/solo/lock. | NOT STARTED | Project 56 | Tracks can be added, reordered, muted, soloed, and locked cleanly. |
| 60 | Animation Tracks | Expose object and camera keyframe tracks directly inside the timeline UI. | NOT STARTED | Project 59, Project 52 | Users can view, select, and drag keyframes directly on timeline rows. |
| 61 | Audio Tracks | Represent audio clips (music, SFX, dialogue) with waveform preview and timing offsets on timeline. | NOT STARTED | Project 59 | Audio clips can be placed, moved, trimmed, and aligned to visual cues on the timeline. |
| 62 | Transition System | Implement clip transitions (cross-dissolve, fade-to-black, wipes, camera cuts). | NOT STARTED | Project 59, Project 40 | Overlapping or adjacent clips execute configured transitions during preview and offline render. |
| 63 | Undo and Redo | Implement a project-wide Undo/Redo command stack covering editor and timeline edits. | NOT STARTED | Project 59, Project 31 | Ctrl+Z / Ctrl+Y reliably reverts and reapplies scene, property, keyframe, and clip edits. |
| 64 | Timeline Playback | Synchronize timeline playhead, multi-track scene/animation evaluation, and audio preview. | NOT STARTED | Project 58, 60, 61, 62 | Pressing Play previews the composed multi-track sequence smoothly in the viewport. |

### TRACK 8 — RENDERING AND VIDEO EXPORT

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 65 | Offline Frame Renderer | Render deterministic, fixed-timestep frames offscreen independent of real-time viewport FPS. | NOT STARTED | Project 37, Project 64 | Given a frame range, renderer evaluates exact frame timestamps and outputs clean frame buffers. |
| 66 | Resolution Manager | Manage output resolution presets (720p, 1080p, 1440p, 4K, vertical 9:16) and aspect ratios. | NOT STARTED | Project 65 | Render targets and camera aspect ratios adapt cleanly to selected export resolution without distorting UI viewport. |
| 67 | Frame Rate Manager | Support standard export FPS presets (24, 30, 60) with exact frame-time mapping. | NOT STARTED | Project 65 | Frame times align accurately to selected FPS across animation, transitions, and audio sync. |
| 68 | Render Queue | Implement background/batched job queue with progress reporting and cancellation. | NOT STARTED | Project 65, 66, 67 | Users can queue scenes/ranges, monitor ETA/frame progress, and cancel cleanly without freezing the app. |
| 69 | Frame Caching | Cache rendered frames on disk with dependency hashes to avoid re-rendering unchanged segments. | NOT STARTED | Project 68 | Unchanged timeline segments reuse cached frames while modified segments re-render accurately. |
| 70 | FFmpeg Integration | Connect FRAMEFLOW to FFmpeg (`ffmpeg.exe`) via pipe or managed process for encoding. | NOT STARTED | Project 65 | Engine locates FFmpeg, spawns encoding process, streams raw/image frames, and captures exit status/logs. |
| 71 | Audio Synchronization | Mix timeline audio tracks and align audio stream sample-accurately with rendered video frames. | NOT STARTED | Project 61, Project 70 | Exported video audio remains locked in sync with visual events from start to finish. |
| 72 | MP4 Export System | Provide full MP4 (H.264/H.265 + AAC) export UI, quality presets, and verification. | NOT STARTED | Project 70, Project 71 | End-to-end export produces playable, audio-synced MP4 files while leaving the editable project intact. |

### TRACK 9 — PROCEDURAL WORLD GENERATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 73 | Procedural Generation Foundation | Create deterministic seeded PRNG, noise library (Perlin/Simplex/FBM), and generator interfaces. | NOT STARTED | Project 18 | Same seed + parameters produce identical deterministic procedural output across runs. |
| 74 | Voxel Engine | Build block registry, voxel grid storage, and greedy/face-culled chunk meshing. | NOT STARTED | Project 73, Project 44 | Voxel meshes cull hidden internal faces and render with low memory and high FPS. |
| 75 | Chunk Management | Implement chunk streaming, dirty-chunk remeshing, and memory budgets around camera/scene bounds. | NOT STARTED | Project 74 | Large voxel areas load/unload chunks smoothly within 4 GB VRAM limits. |
| 76 | Terrain Generation | Generate heightmap/biome/3D-noise terrains (both voxel and smooth mesh). | NOT STARTED | Project 73, Project 75 | Configurable procedural landscapes (plains, hills, mountains, valleys) generate from seeds. |
| 77 | Vegetation Generator | Procedurally generate and scatter trees, bushes, grass, and foliage using instancing. | NOT STARTED | Project 76, Project 44 | Foliage scatters naturally by biome/slope and renders efficiently via instancing. |
| 78 | Building Generator | Procedurally generate modular buildings, interiors/exteriors, and ruins from rule sets. | NOT STARTED | Project 73, Project 14 | Buildings generate with configurable footprints, heights, roofs, windows, and damage variations. |
| 79 | Road Generator | Generate road networks, paths, intersections, and terrain conformity. | NOT STARTED | Project 76, Project 78 | Roads connect regions cleanly across terrain with street markings/curbs. |
| 80 | City Generator | Compose terrain, roads, buildings, and props into full procedural city districts. | NOT STARTED | Project 77, 78, 79 | Complete city blocks generate deterministically and remain individually editable as scene objects. |
| 81 | Environment Presets | Package curated parametric presets (forest, desert, snowy village, ruined city, stylized valley). | NOT STARTED | Project 80 | One-click presets populate editable scenes ready for camera/character placement. |

### TRACK 10 — CHARACTER AND RIGGING ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 82 | 3D Model Importer | Integrate Assimp / glTF loader for meshes, materials, hierarchies, and embedded textures. | NOT STARTED | Project 17, Assimp | External `.gltf`/`.glb`/`.fbx`/`.obj` models import cleanly into FRAMEFLOW assets and scenes. |
| 83 | Character System | Create high-level Character entity uniting mesh, skeleton, materials, and animation controller. | NOT STARTED | Project 82, Project 19 | Characters instantiate in scenes as editable units with inspectable components. |
| 84 | Skeleton System | Implement bone hierarchy, bind poses, inverse bind matrices, and bone transform buffers. | NOT STARTED | Project 82 | Skeleton structures load from glTF/Assimp or procedural rigs and compute accurate bone palettes. |
| 85 | Rigging Support | Add skeletal constraints, IK basics (2-bone/look-at), and attachment sockets (hands/head). | NOT STARTED | Project 84 | Props attach to bone sockets; basic IK targets guide limbs and head look-at. |
| 86 | Skeletal Animation | Implement GPU vertex skinning shaders and skeletal keyframe clip evaluation/blending. | NOT STARTED | Project 84, Project 53 | Skinned characters animate smoothly via GPU bone matrices without CPU vertex-skinning bottlenecks. |
| 87 | Pose Editor | Add interactive viewport bone picking and pose keyframing in the editor. | NOT STARTED | Project 85, Project 24 | Users can rotate/move character bones directly in the viewport and keyframe poses. |
| 88 | Character Movement | Implement path following, walk/run cycle blending, ground clamping, and root motion support. | NOT STARTED | Project 86, Project 76 | Characters navigate paths across terrain/streets with synced locomotion cycles. |
| 89 | Facial Animation | Support blendshapes/morph targets and/or 2D/rigged facial expression channels. | NOT STARTED | Project 83, Project 52 | Characters animate blinking, mouth shapes (visemes), and emotional expressions over time. |
| 90 | Animation Retargeting | Map skeletal animation clips across compatible character rigs of differing proportions. | NOT STARTED | Project 84, Project 86 | Shared animation clips play cleanly on multiple character models without severe distortion. |

### TRACK 11 — MINECRAFT ANIMATION MODULE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 91 | Block Character Creator | Build customizable Minecraft-style articulated block character generator (skins, limbs, bends, gear). | NOT STARTED | Project 83, Project 74 | Users can generate/customize block characters from skin textures and equip items/armor. |
| 92 | Minecraft World Generator | Generate Minecraft-style voxel biomes, structures, torches/blocks, and atmospheric lighting. | NOT STARTED | Project 75, Project 76, 77 | Voxel worlds generate with recognizable block aesthetics and editable blocks/regions. |
| 93 | Character Animation Library | Build reusable procedural/keyframed Minecraft actions (walk, sprint, mine, swing, sit, react). | NOT STARTED | Project 91, Project 86 | Library clips drop onto block characters on the timeline cleanly. |
| 94 | Character Interaction System | Support item pickup/hold, block breaking/placing, doors/chests, and character-to-character interactions. | NOT STARTED | Project 93, Project 85 | Interactions synchronize character animations with object/world state changes. |
| 95 | Cinematic Camera System | Add camera rigs (dolly, crane, orbit, handheld shake, look-at tracking) tailored for block storytelling. | NOT STARTED | Project 12, Project 52 | Camera rigs produce smooth cinematic shots following characters/action. |
| 96 | Minecraft Environment Editor | Add brush/block placement, time-of-day, and prop placement tools inside the editor. | NOT STARTED | Project 92, Project 29 | Users can sculpt/modify generated voxel environments directly inside the viewport. |
| 97 | Story Scene Builder | Assemble multi-shot Minecraft sequences from character actions, camera cuts, and environments. | NOT STARTED | Project 94, 95, 96, 59 | Multi-scene block stories assemble cleanly on the timeline. |
| 98 | Survival Story Templates | Provide parameterized templates (first night, cave exploration, base defense, boss encounter). | NOT STARTED | Project 97 | Templates generate editable starter projects ready for customization. |
| 99 | Complete Minecraft Animation | End-to-end milestone: produce and export a full editable long-form Minecraft-style animated video. | NOT STARTED | Project 98, Project 72 | Complete multi-minute Minecraft animation edited, previewed, and exported to MP4 with preserved project files. |

### TRACK 12 — ANIME AND CARTOON ANIMATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 100 | Cel Shading Renderer | Implement stepped toon diffuse ramps, rim lighting, and stylized specular highlights. | NOT STARTED | Project 37, Project 17 | Materials render crisp anime/toon lighting bands with configurable shadow tinting. |
| 101 | Outline Renderer | Implement clean style-tuned outlines (inverted-hull with distance scaling and/or screen-space edge pass). | NOT STARTED | Project 100, Project 36 | Characters and props render clean, thickness-controlled ink outlines without z-artifacting. |
| 102 | Anime Material System | Build specialized anime shaders/materials (hair highlights, eye shading, cloth/skin ramps). | NOT STARTED | Project 100, Project 101 | Anime assets render with authentic stylized hair/skin/eye material controls. |
| 103 | Facial Expression System | Create expressive anime/cartoon emotion presets, eye/mouth rigs, and sweat/blush/VFX overlays. | NOT STARTED | Project 89, Project 102 | Characters switch and blend expressive anime/cartoon emotions on timeline tracks. |
| 104 | Anime Environment Generator | Generate stylized painted-feel environments (skies, clouds, cherry blossoms, stylized streets/interiors). | NOT STARTED | Project 81, Project 100 | Stylized backgrounds harmonize visually with cel-shaded characters. |
| 105 | Stylized Action Animation | Support smear frames, speed lines, impact frames, hit-stop timing, and stepped/2s animation curves. | NOT STARTED | Project 51, Project 103 | Action sequences support snappy anime timing (e.g., animating on 2s, hit-stop, speed lines). |
| 106 | Cartoon Character System | Support squash-and-stretch rigs, exaggerated proportions, and cartoon material presets. | NOT STARTED | Project 83, Project 100 | 3D cartoon characters deform with expressive squash-and-stretch and vibrant shading. |
| 107 | Visual Style Presets | Provide unified style switching/presets for Minecraft, Anime, 3D Cartoon, and Realistic modes. | NOT STARTED | Project 106, Project 99 | Scenes/templates load coherent renderer, lighting, and material configurations per style. |

### TRACK 13 — REALISTIC CINEMATIC ENGINE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 108 | Advanced Material Rendering | Implement metallic-roughness PBR, AO, emissive, detail maps, and IBL approximations within VRAM budget. | NOT STARTED | Project 39, Project 43 | Realistic assets render physically plausible surface response under varied lighting. |
| 109 | Advanced Lighting | Add area/spot/volumetric-style light shafts, soft shadows, and multi-light culling/budgeting. | NOT STARTED | Project 38, Project 108 | Dramatic moody lighting scenes run cleanly on RTX 3050 without exceeding 4 GB VRAM. |
| 110 | Atmospheric Effects | Implement layered fog, dust motes, god-rays approximation, and atmospheric perspective. | NOT STARTED | Project 42, Project 109 | Scenes exhibit believable depth and mood across indoor and outdoor settings. |
| 111 | Weather System | Add dynamic rain, snow, lightning flashes, wet surface roughness modulation, and wind. | NOT STARTED | Project 110, Project 108 | Weather presets alter lighting, particles, and material wetness dynamically over timeline time. |
| 112 | Particle Engine | Build GPU/instanced particle system for smoke, fire, sparks, muzzle flash, dust, and debris. | NOT STARTED | Project 44, Project 110 | Thousands of alpha/additive particles simulate and render smoothly at interactive/offline rates. |
| 113 | Destruction Effects | Implement pre-fractured/procedural debris bursts, collapsed structure props, and impact decals. | NOT STARTED | Project 112, Project 78 | Controlled destruction sequences play deterministically on timeline scrub and offline export. |
| 114 | Cinematic Camera Effects | Add depth of field (bokeh), chromatic aberration, film grain, motion blur approximation, and LUT grading. | NOT STARTED | Project 40, Project 95 | Cinematic post-process stack elevates realism with controllable per-shot parameters. |
| 115 | Realistic Environment Generator | Generate abandoned cities, military outposts, ruined highways, and zombie-apocalypse set pieces. | NOT STARTED | Project 80, Project 108, 110 | Detailed apocalyptic/military environments generate deterministically and remain editable. |
| 116 | Cinematic Story Production | End-to-end milestone: produce and export a realistic cinematic survival story sequence. | NOT STARTED | Project 115, 114, 72 | Realistic multi-shot cinematic video exported to MP4 with preserved editable scene/timeline data. |

### TRACK 14 — AUDIO AND AI STORY GENERATION

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 117 | Audio Engine | Integrate OpenAL Soft for multi-track decoding, mixing, spatial/2D playback, and offline mixdown. | NOT STARTED | Project 61, OpenAL Soft | Engine loads WAV/OGG/MP3 (via decoder/FFmpeg), plays back in sync with timeline, and mixes to WAV/PCM. |
| 118 | Sound Effects System | Manage SFX library, event-triggered timeline markers (footsteps, impacts, ambience), and pitch/gain variation. | NOT STARTED | Project 117 | Animation/scene events or timeline clips trigger synchronized sound effects cleanly. |
| 119 | Voiceover System | Support dialogue track placement, subtitles/captions timing, and viseme/lip-sync hookups. | NOT STARTED | Project 117, Project 89 | Dialogue clips drive timeline subtitles and character mouth animation hooks. |
| 120 | Audio Automation | Implement keyframed volume envelopes, ducking (music under dialogue), fades, and pan automation. | NOT STARTED | Project 117, Project 51 | Audio curves edit visually on timeline and apply accurately to both preview and MP4 export. |
| 121 | Story Structure Engine | Define narrative beats (setup, inciting incident, escalation, climax, resolution) and pacing rules. | NOT STARTED | Project 59 | Structured story outlines map cleanly into ordered scene beats with duration estimates. |
| 122 | Scene Planning System | Translate story beats into scene specs (locations, time of day, style, mood, active cast). | NOT STARTED | Project 121, Project 107 | Planner generates valid scene blueprints for each story beat. |
| 123 | Character and Environment Assignment | Automatically select/generate matching environment presets, props, and character rigs for planned scenes. | NOT STARTED | Project 122, Project 81, 83 | Planned scenes populate with coherent environments and posed/rigged characters. |
| 124 | Camera and Action Planner | Generate shot lists, camera framing, transitions, and character blocking/action clips per beat. | NOT STARTED | Project 123, Project 95 | Planner outputs non-overlapping shots, camera keyframes, and action tracks onto the timeline. |
| 125 | Story JSON Format | Formalize versioned JSON schema bridging AI/scripted stories with editable FRAMEFLOW projects. | NOT STARTED | Project 26, Project 124 | Any Story JSON validates against schema and imports/exports losslessly to editable project structures. |
| 126 | Text-to-Scene Generation | Convert user text prompts/scripts into complete editable Story JSON and populated FRAMEFLOW timelines. | NOT STARTED | Project 125 | Prompt input generates a full multi-scene editable project (not a flat video) ready for user tweaking. |

### TRACK 15 — ADVANCED AI, OPTIMIZATION AND RELEASE

| # | Project Name | Description | Status | Dependencies | Completion Criteria |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 127 | AI Character Assistance | Assist users with pose suggestions, expression tuning, action variations, and dialogue timing edits. | NOT STARTED | Project 126, Project 87 | AI-assisted edits apply as standard undoable commands on existing character tracks. |
| 128 | AI Environment Assistance | Assist users with set dressing, lighting mood adjustments, weather suggestions, and prop placement. | NOT STARTED | Project 126, Project 81 | AI suggestions modify scene data cleanly without overwriting manual user edits. |
| 129 | Selective Regeneration | Implement fine-grained dependency graph so edits regenerate only affected scenes, tracks, or cached frames. | NOT STARTED | Project 69, Project 125 | Changing an object, camera, or audio track invalidates and re-renders only minimal affected outputs. |
| 130 | Asset Cache System | Build persistent content-addressed asset & thumbnail/mesh/texture cache across projects. | NOT STARTED | Project 32, Project 69 | Repeated assets load rapidly from cache while respecting disk and RAM/VRAM caps. |
| 131 | Node-Based Editor | Add visual node-graph editor for procedural shaders, world generation rules, or animation/story logic. | NOT STARTED | Project 28, Project 73 | Node graph edits compile/evaluate cleanly and serialize inside project files. |
| 132 | Non-Destructive Editing | Audit and enforce layered overrides so procedural/AI outputs can always be tweaked without loss. | NOT STARTED | Project 129, Project 63 | Re-running procedural/AI generators preserves user overrides cleanly. |
| 133 | GPU Optimization | Profile and optimize shaders, VRAM pooling, LODs, and instancing specifically for RTX 3050 4 GB VRAM. | NOT STARTED | Project 45, Project 109 | Complex multi-style scenes stay within < 4 GB VRAM with zero out-of-memory crashes. |
| 134 | Memory Management | Audit and optimize CPU RAM (< 16 GB), custom arenas/pools, streaming, and leak-free shutdown. | NOT STARTED | Project 133 | Long editing & export sessions exhibit bounded RAM growth and zero memory leaks under diagnostics. |
| 135 | Crash Recovery | Implement periodic project autosave, lockfiles, dirty-state detection, and startup recovery dialog. | NOT STARTED | Project 26, Project 63 | Simulated crash restores recent unsaved scene/timeline edits cleanly on relaunch. |
| 136 | FRAMEFLOW Release | Final stabilization, end-to-end tests across all 4 styles, user documentation, and Windows release packaging. | NOT STARTED | Projects 1–135 | Packaged Windows build passes full QA checklist across Minecraft, Anime, Cartoon, and Realistic workflows. |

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
| **Completed Projects** | 1 |
| **Projects In Progress** | 0 |
| **Blocked Projects** | 0 |
| **Needs Review Projects** | 0 |
| **Deferred Projects** | 0 |
| **Not-Started Projects** | 135 |
| **Overall Completion Percentage** | 0.7% (1 / 136) |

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

### DEC-002: OpenGL 4.5+ Rendering API Instead of WebGL / DirectX 12 / Vulkan
- **Date:** 29-12-2026
- **Topic:** Graphics API selection
- **Previous approach:** None (project inception)
- **Selected approach:** OpenGL 4.5 target (with vendored GLAD 2.0.8 generated for `gl:core=4.6` currently in `external/glad`).
- **Reason:** Strong balance between modern GPU capabilities (instancing, FBOs, compute/shaders if needed, bindless/DSA options) and manageable implementation complexity for an incrementally built 136-project engine.
- **Alternatives considered:** WebGL (too limited/browser-bound), Vulkan/DirectX 12 (excessive boilerplate delaying early tracks), OpenGL 3.3 (lacks useful modern 4.5 features).
- **Consequences:** Fast iteration in Tracks 1–5; note that vendored `external/glad` header targets 4.6 core—Project 2 should verify whether context creation requests 4.5 or 4.6 on the RTX 3050 driver (or regenerate GLAD for 4.5 if strict 4.5 matching is desired).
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

### DEC-003: Dear ImGui (with Docking) for Native Editor Interface
- **Date:** 29-12-2026
- **Topic:** Editor GUI framework
- **Previous approach:** None (project inception)
- **Selected approach:** Dear ImGui (docking-enabled `v1.93.2 WIP` observed in `external/imgui/`) integrated via GLFW + OpenGL backends.
- **Reason:** Lightweight, immediate-mode C++ UI with docking support, zero external runtime bloat, and effortless integration with OpenGL viewport framebuffers.
- **Alternatives considered:** Qt (heavy build/licensing overhead), Win32 native controls (slow to iterate for custom timelines/node graphs), Web UI overlay.
- **Consequences:** Fast editor iteration in Track 4 and Track 7; custom timeline and node-graph widgets will be authored in ImGui draw lists.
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

### DEC-004: CMake as the Project Build System
- **Date:** 29-12-2026
- **Topic:** Build orchestration
- **Previous approach:** None (project inception)
- **Selected approach:** CMake supporting VS Code-compatible workflows and Windows C++ toolchains (MSYS2 UCRT64 `g++`/`ninja` observed on PATH; MSVC compatible if configured cleanly).
- **Reason:** Standard C++ ecosystem support for vendored libraries (`external/`), `FetchContent` or `find_package`, and multi-IDE compatibility.
- **Alternatives considered:** Visual Studio `.sln` only (less portable across toolchains), Meson, custom Makefiles.
- **Consequences:** Requires maintaining clean, modular `CMakeLists.txt` files without hardcoding compiler-specific paths.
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

### DEC-005: JSON (nlohmann/json) for Project and Story Serialization
- **Date:** 29-12-2026
- **Topic:** Editable project and story serialization format
- **Previous approach:** None (project inception)
- **Selected approach:** `nlohmann/json` for human-readable, diffable, schema-versioned scene, project, and AI story files (paired with external/binary assets for large meshes/textures/audio).
- **Reason:** Aligns with editable-project philosophy, easy inspection/debugging by both users and AI agents, and seamless integration with C++ structs.
- **Alternatives considered:** Binary-only custom format (not human/AI-inspectable), XML (verbose), YAML.
- **Consequences:** Large procedural arrays (like dense voxel chunks) should reference binary/compressed sidecar data or seed+delta representations rather than bloating JSON files.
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

### DEC-006: Editable Project Separation & Selective Regeneration Architecture
- **Date:** 29-12-2026
- **Topic:** Non-destructive project model
- **Previous approach:** None (project inception)
- **Selected approach:** Strict separation of Scene, Animation, Audio, Rendering, and Export data, coupled with future dependency-based selective regeneration.
- **Reason:** Core product identity—users must be able to tweak any object, camera, keyframe, or audio clip without regenerating the entire video.
- **Alternatives considered:** Destructive procedural baking or direct-to-MP4 streaming without retained project state.
- **Consequences:** All procedural and AI generators (Tracks 9, 11, 14, 15) must emit standard editable scene/animation/timeline data rather than opaque one-off outputs.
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

### DEC-007: Hardware-Constrained Optimization Baseline (RTX 3050 4 GB VRAM / 16 GB RAM)
- **Date:** 29-12-2026
- **Topic:** Resource budgets and rendering strategy
- **Previous approach:** None (project inception)
- **Selected approach:** Design all rendering, voxel, particle, texture, and caching subsystems around strict 4 GB VRAM and 16 GB RAM constraints (instancing, batching, culling, mip/resolution budgets, offline frame stepping for ultra-heavy passes).
- **Reason:** Matches actual development and target laptop hardware (ASUS TUF F15, Intel Core i5 11th Gen, RTX 3050 Laptop 4 GB VRAM, 16 GB RAM).
- **Alternatives considered:** Targeting high-VRAM real-time path tracing or unbudgeted 4K textures.
- **Consequences:** Keeps interactive viewport fast and prevents OOM crashes on realistic/city/voxel scenes.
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
│   ├── Core/
│   │   ├── Application.hpp    # Top-level application lifecycle interface
│   │   └── Application.cpp    # Main loop & subsystem startup/shutdown
│   └── Platform/
│       ├── Window.hpp         # Native window abstraction interface
│       └── Window.cpp         # GLFW window creation, events, shutdown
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
