# FRAMEFLOW — User Guide & Current Build Instructions

Welcome to **FRAMEFLOW**! This guide explains what currently exists in the project, how to build and run it on your Windows 11 laptop, what you should see, and what comes next — written in plain English without assuming advanced C++ knowledge.

---

## A. What We Created

We completed **Track 1 — Project 8: FRAMEFLOW Core Architecture** (finishing all 8 projects of **Track 1 — Engine Foundation**!).

FRAMEFLOW is now organized into clean, modular engine libraries (`FrameFlowCore`, `FrameFlowPlatform`, `FrameFlowRenderer`) with a centralized logger (`Logger.hpp/.cpp`) and automatic Debug OpenGL error checks, while still rendering the rotating 3D cube cleanly.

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
2. You will see a **dark slate-blue background** with a **smoothly rotating 3D cube** featuring six solid colored faces (red, green, blue, gold, lavender, teal) with proper 3D depth occlusion.
3. Resizing the window updates the OpenGL viewport and aspect ratio without stretching the cube.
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
- Modular CMake architecture (`FrameFlowCore`, `FrameFlowPlatform`, `FrameFlowRenderer`, `FRAMEFLOW` executable).
- Centralized logging (`core::LogInfo`, `core::LogWarn`, `core::LogError`) and Debug OpenGL error checks.
- C++20 compilation with MSYS2 UCRT64 `g++` + `cmake` + `ninja`.
- Native `FRAMEFLOW` window with OpenGL 4.5 Core context, GLAD loader, VSync delta-time rendering loop, GLSL shaders, depth testing (`GL_DEPTH_TEST`), and indexed 3D cube rendering.
- **Memory & resource safety:** Built with RAII ownership so GPU buffers/shaders and GLFW windows are released cleanly before context shutdown with zero leaks.

### Not Implemented Yet
- GLM 3D vector/matrix math integration (Projects 9–10).
- Cameras, textures, lighting, scenes, ImGui editor, animation, audio, or MP4 export (Projects 11–136).

---

## J. Next Task

**Track 2 — Project 9: Vector Mathematics**

Next, we will start **Track 2 (Mathematics and 3D Rendering)** by integrating **GLM** (already installed in MSYS2 UCRT64) into `FrameFlowCore`, adding clean 2D/3D/4D vector math helpers, and writing our first automated math tests.
