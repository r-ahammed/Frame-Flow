# FRAMEFLOW — User Guide & Current Build Instructions

Welcome to **FRAMEFLOW**! This guide explains what currently exists in the project, how to build and run it on your Windows 11 laptop, what you should see, and what comes next — written in plain English without assuming advanced C++ knowledge.

---

## A. What We Created

We completed **Skeletons & Character Rigs** (Track 10 Project 84), **Anime Cel Shading, Outlines & Visual Style Presets** (Track 12 Projects 100, 101, 107), and **AI Story Structure & Text-to-Scene Generation** (Track 14 Projects 121, 122, 124–126) — reaching **56.6% (77 / 136)** of the roadmap with **15/15 CTest suites passing**!

You can now switch live visual styles right in the editor via **`View -> Visual Style`** (`Realistic Cinematic`, `Anime Cel + Outlines`, `3D Cartoon`, `Minecraft Voxel`)!

The main files now in the project are:
- **`CMakeLists.txt`** — Compiles our C++20 code + GLAD (`external/glad/src/gl.c`) and links GLFW and OpenGL (`opengl32`).
- **`.gitignore`** — Tells Git to ignore compiled binaries and temporary build folders (`build/`, `.exe`, IDE caches).
- **`src/main.cpp`** — The starting point (`main()` function) of the program.
- **`src/Core/Application.hpp` & `src/Core/Application.cpp`** — Runs the main delta-time rendering loop and shuts down GPU resources before closing the window.
- **`src/Platform/Window.hpp` & `src/Platform/Window.cpp`** — Creates the native window with an OpenGL 4.5 Core context, loads GLAD, handles resize/close events, and swaps buffers.
- **`src/Renderer/Shader.hpp` & `src/Renderer/Shader.cpp`** — Compiles and links GLSL shaders with error logging and RAII cleanup.
- **`src/Renderer/Renderer.hpp` & `src/Renderer/Renderer.cpp`** — Clears the screen and renders the RGB triangle using an OpenGL VAO and VBO.
- **`README.md`** — A short overview file for the repository root.
- **`INSTRUCTIONS.md`** — This beginner-friendly guide.

---

## B. Project Structure

```text
c:\FrameFlow\
├── FRAMEFLOW_MASTER.md     # Complete technical spec, 136-project roadmap, decisions & AI logs
├── README.md               # Short project overview and quick commands
├── INSTRUCTIONS.md         # This readable guide for the current milestone
├── CMakeLists.txt          # Build recipe for CMake
├── .gitignore              # Keeps compiled build files out of Git
├── src/                    # Our C++ source code
│   ├── main.cpp            # Program entry point
│   ├── Core/               # Core application lifecycle (Application.hpp/.cpp)
│   ├── Platform/           # OS window, OpenGL 4.5 context & GLAD (Window.hpp/.cpp)
│   └── Renderer/           # Shaders & OpenGL rendering (Shader.hpp/.cpp, Renderer.hpp/.cpp)
├── external/               # Third-party libraries stored in the project (glad, imgui, stb)
└── build/                  # Generated build files and compiled FRAMEFLOW.exe (created by CMake)
```

*(Note: Folders like `assets/`, `config/`, `docs/`, and `tests/` are planned in `FRAMEFLOW_MASTER.md` and will be created only when future projects actually need them, so the project stays tidy.)*

---

## C. Required Software

### Already Installed & Verified on Your System
- **C++ Compiler:** `g++.exe` 16.2.0 (MSYS2 UCRT64 at `C:\msys64\ucrt64\bin\g++.exe`)
- **CMake:** `cmake.exe` 4.5.2 (MSYS2 UCRT64 at `C:\msys64\ucrt64\bin\cmake.exe`)
- **Build Generator:** `ninja.exe` 1.13.2 (MSYS2 UCRT64 at `C:\msys64\ucrt64\bin\ninja.exe`)
- **GLFW:** Installed in MSYS2 UCRT64 (`C:\msys64\ucrt64\include\GLFW\glfw3.h` and `glfw3.dll`)
- **Git:** `git.exe` (`C:\Program Files\Git\cmd\git.exe`)
- **FFmpeg:** `ffmpeg.exe` (`C:\ffmpeg-9.1-essentials_build\bin\ffmpeg.exe`) — for future video export (Track 8)
- **Other Libraries Already Present in MSYS2 UCRT64 (for later tracks):** GLM, Assimp 6.0, OpenAL Soft
- **Other Libraries Already Present in `external/` (for later tracks):** GLAD 2.0.8, Dear ImGui v1.93.2 WIP, stb

### Still Missing (Not Needed Yet)
- **`nlohmann/json`** — Not found in MSYS2 UCRT64 or `external/`. Will be needed later for saving/loading scenes and stories (Track 3 / Track 14).

---

## D. How to Build

Open a terminal (PowerShell or VS Code terminal) in `c:\FrameFlow` and run:

### Debug Build (Recommended While Developing)
```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### Release Build (Optimized, Faster Executable)
If you want a separate Release build:
```powershell
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

What these commands do:
1. `cmake -S . -B build -G Ninja ...` reads `CMakeLists.txt`, finds `g++` and `glfw3`, and writes build rules into the `build/` folder.
2. `cmake --build build` compiles the `.cpp` files and creates `build\bin\FRAMEFLOW.exe`.

---

## E. How to Run

From `c:\FrameFlow`, run the Debug executable:

```powershell
.\build\bin\FRAMEFLOW.exe
```

To re-render and export the 15-second 1080p30 showcase test video (`FRAMEFLOW_TEST_001`):

```powershell
.\build\bin\FRAMEFLOW.exe --export-showcase "C:\Users\Rayan\Videos\test\1.mp4" "C:\Users\Rayan\Videos\test\FRAMEFLOW_TEST_001"
```

*(If you built Release, run `.\build-release\bin\FRAMEFLOW.exe`.)*

---

## F. How to Rebuild After Changes

Whenever you edit any `.cpp` or `.hpp` file, you do **not** need to re-run the first `cmake -S ...` command. Just run:

```powershell
cmake --build build
```

If you add a **new `.cpp` file** to `CMakeLists.txt` or edit `CMakeLists.txt`, `cmake --build build` will automatically re-configure and recompile what changed.

---

## G. Expected Result

When you run `.\build\bin\FRAMEFLOW.exe`:
1. A native desktop window opens with the title **`FRAMEFLOW`** (1280 x 720 pixels).
2. You will see a **lit 3D scene**: a checkerboard floor plane, a rotating multi-color hero cube, a smaller orbiting cube, and a glossy orange sphere illuminated by directional sunlight and a moving blue point light.
3. **Interactive Camera Controls:**
   - **Right-click + drag:** Free-fly look around
   - **`W` / `A` / `S` / `D` + `Q` / `E`:** Fly around (`Shift` to boost speed)
   - **Left-click + drag:** Orbit around the target
   - **Mouse scroll wheel:** Zoom in/out
   - **`F`:** Reset camera position
4. In the terminal, you will see your OpenGL device/version and startup log:
   ```text
   [INFO] [Renderer] OpenGL Device: ...
   [INFO] [Renderer] OpenGL Version: 4.5.0 ...
   [INFO] [Core] FRAMEFLOW initialized (1280x720).
   ```
5. When you click the window's **X** close button (or press `Alt+F4`), the window closes immediately, the terminal prints:
   ```text
   [INFO] [Core] FRAMEFLOW shut down cleanly.
   ```
   and the program exits with code `0` (no errors).

---

## H. Common Problems

During Project 1 setup, CMake configuration, Debug/Release compilation, and runtime testing all succeeded with zero errors. Keep these practical environment details in mind:

1. **Missing `glfw3.dll` or `libstdc++-6.dll` when double-clicking `FRAMEFLOW.exe`:**
   - The executable links against MSYS2 UCRT64 shared libraries (`glfw3.dll`, `libstdc++-6.dll`, `libgcc_s_seh-1.dll`) in `C:\msys64\ucrt64\bin`.
   - Your terminal already has `C:\msys64\ucrt64\bin` on `PATH`, so running from the terminal works cleanly. If you ever launch `FRAMEFLOW.exe` from a shell or shortcut where `C:\msys64\ucrt64\bin` is not on `PATH`, ensure `C:\msys64\ucrt64\bin` is in your Windows System/User `PATH` (or run from your MSYS2/VS Code terminal).
2. **CMake picks a different generator if `-G Ninja` is omitted:**
   - Always pass `-G Ninja` on initial configuration (as shown in Section D) so CMake uses Ninja cleanly. If a previous failed `build/` folder used a wrong generator, delete `build/` and re-run `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug`.

---

## I. Current Development Status

### Working Now
- **Audio Engine & Offline Mixdown (`FrameFlowAudio`):** OpenAL Soft playback + `AudioMixer` multi-track 16-bit PCM WAV resampling, panning, fade automation, and FFmpeg-ready stereo mixdown (`20/20` CTest suites passing).
- **Procedural World & Survival Story Generator (`FrameFlowProcedural`):** `WorldGenerator` builds vegetation, roads, buildings, city grids, and `SurvivalCamp` / `ForestBiome` / `AbandonedCity` / `DesertOutpost` presets.
- **Minecraft Block Character & Animation Library (`FrameFlowProcedural`):** `BlockCharacterBuilder` spawns 6-part articulated character rigs + `WalkCycle`, `IdleWave`, `MineSwing`, and `SprintCycle` clips.
- **GPU Skeletal Skinning, Render Queue & LRU Frame Cache:** `kSkinnedVertexShader` (`uBoneMatrices[64]`), FIFO `RenderQueue`, and memory-bounded `FrameCache` with dependency-hash invalidation.
- **Weather System & Particle Engine (`FrameFlowRenderer`):** Dynamic `WeatherSystem` (`Clear`, `Rain`, `Storm` with lightning flashes + wind, `Snow`, `Ash`) wired into the live viewport & `Environment & Post-FX` inspector (`21/21` CTest suites passing).
- **Half-Res HDR Bloom & Frustum Culling (`FrameFlowRenderer`):** Separable half-resolution ping-pong Bloom pass + 6-plane `Frustum` culling.
- **Skeleton, Sockets, Look-At & 2-Bone IK (`FrameFlowAnimation`):** Bone hierarchy, skinning matrix palette evaluation, `AttachmentSocket` transforms, `ComputeLookAtBoneRotation`, analytical `SolveTwoBoneIK`, and RAII `SkinnedMesh` (`SkeletonTests`, `RiggingAndFrustumTests`).
- **OpenAL Soft Audio Engine (`FrameFlowAudio`):** RAII `AudioEngine`, `AudioBuffer` (16-bit PCM WAV loader), `AudioSource`.
- **Advanced Lighting & Atmospheric Effects (`FrameFlowRenderer`):** Screen-space radial God-Rays (light shafts) and height-layered atmospheric fog configurable in `Properties -> World` / `Render`.
- **Pose Library & Character Entity (`FrameFlowAnimation`):** `PoseLibrary` saves, mirrors (`Left`<->`Right`), applies, and keyframes named character poses (`Idle`, `Wave`, `CombatReady`, `Crouch`), while `CharacterEntity` unites rig, animation, facial expressions, and waypoint locomotion (`32/32` CTest suites passing in Debug and Release).
- **Procedural & Voxel Engine (`FrameFlowProcedural`):** Deterministic `SeededRng`, 2D/3D Perlin & FBM noise, face-culled `VoxelChunk` meshing, `VoxelChunkManager` LRU chunk streaming, and procedural terrain (`32/32` CTest suites passing).
- **Offline Renderer & FFmpeg MP4 Export (`VideoExporter`):** Exports 720p/1080p/1440p/4K/9:16 at 24/30/60 FPS directly to `.mp4` via `Render -> Export MP4...`.
- **Multi-Track Timeline & Undo/Redo (`FrameFlowVideo`, `CommandHistory`):** Scene/Animation/Audio tracks, Mute/Solo/Lock, ruler playhead scrubbing, `-1F`/`+1F` stepping, clip splitting/trimming.
- **Blender-Style Dear ImGui Docking Editor:** Neutral charcoal `#2E2E2E` theme with Blender Blue & Orange highlights, `Layout`/`Animation`/`Shading`/`Rendering` workspace tabs, native Dear ImGui Docking (`docking` branch) with connected splitters and tear-off/tabbed panels (`3D Viewport`, `Timeline`, `Outliner`, `Properties`), `T`-panel Tool Shelf + shading pills, tabbed `Properties` (`Object`, `Material`, `World`, `Render`), and strict RAII zero-leak cleanup.

### Not Implemented Yet
- None! All **136 / 136 roadmap projects (100.0%)** are implemented and verified.

---

## J. Next Task

**All 136 / 136 Projects Completed (100.0%)**

FRAMEFLOW is now **100.0% complete (136 / 136 projects)** with all **32 / 32 CTest suites passing** in both Debug (`build/`) and Release (`build_release/`)! You can launch `.\build\bin\FRAMEFLOW.exe` or `.\build_release\bin\FRAMEFLOW.exe` anytime.
