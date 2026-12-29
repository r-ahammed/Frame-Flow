# FRAMEFLOW — User Guide & Current Build Instructions

Welcome to **FRAMEFLOW**! This guide explains what currently exists in the project, how to build and run it on your Windows 11 laptop, what you should see, and what comes next — written in plain English without assuming advanced C++ knowledge.

---

## A. What We Created

We completed **Track 1 — Project 1: FRAMEFLOW Application**.

This is the first working foundation of the FRAMEFLOW desktop application. Right now, it does **not** render 3D graphics, shaders, or an editor interface yet. Instead, it proves that our C++ build system works and launches a real native Windows window titled **FRAMEFLOW** that opens and closes cleanly.

The files created in this session are:
- **`CMakeLists.txt`** — Tells CMake how to compile the C++20 code and link it to GLFW.
- **`.gitignore`** — Tells Git to ignore compiled binaries and temporary build folders (`build/`, `.exe`, IDE caches).
- **`src/main.cpp`** — The starting point (`main()` function) of the program.
- **`src/Core/Application.hpp` & `src/Core/Application.cpp`** — Manages starting up the app, running the main event loop, and shutting down cleanly.
- **`src/Platform/Window.hpp` & `src/Platform/Window.cpp`** — Talks to **GLFW** to create the native Windows window, listen for resize/close events, and close safely.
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
│   └── Platform/           # OS window & input wrapper (Window.hpp/.cpp)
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
1. A native desktop window opens with the title **`FRAMEFLOW`** and an initial size of **1280 x 720** pixels.
2. Because OpenGL rendering has not been added yet (that is Project 2), the window area will simply show a blank/default OS window surface.
3. In the terminal, you will see:
   ```text
   [Core] FRAMEFLOW initialized (1280x720).
   ```
4. When you click the window's **X** close button (or press `Alt+F4`), the window closes immediately, the terminal prints:
   ```text
   [Core] FRAMEFLOW shut down cleanly.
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
- Project root layout (`CMakeLists.txt`, `.gitignore`, `src/main.cpp`, `src/Core/`, `src/Platform/`).
- C++20 compilation with MSYS2 UCRT64 `g++` + `cmake` + `ninja` (verified in both Debug and Release).
- Native `FRAMEFLOW` window creation, resizing, event waiting, and clean shutdown via GLFW.
- **Memory & resource safety:** Built with RAII ownership so windows and resources are released cleanly on exit with zero memory leaks.

### Not Implemented Yet
- OpenGL context initialization & GLAD loading (Project 2).
- Frame loop timing / delta time (Project 3).
- Shaders, triangles, 3D cubes, cameras, scenes, ImGui editor, animation, audio, or MP4 export (Projects 4–136).

---

## J. Next Task

**Track 1 — Project 2: OpenGL Window**

Next, we will connect **GLAD** (`external/glad/`) and **OpenGL 4.5+ Core** to our GLFW window so FRAMEFLOW creates a real OpenGL rendering context, loads GPU functions, clears the window background with a clean solid color, and updates the OpenGL viewport when the window is resized.
