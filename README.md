# FRAMEFLOW

**FRAMEFLOW** is a native Windows C++20 and OpenGL procedural video-generation engine with an integrated non-destructive video editor.

> **Documentation Guide:**
> - For full project architecture, roadmap (136 projects), technical decisions, and AI continuity logs, see [FRAMEFLOW_MASTER.md](FRAMEFLOW_MASTER.md).
> - For beginner-friendly build, run, and verification steps for the current milestone, see [INSTRUCTIONS.md](INSTRUCTIONS.md).

## Current Milestone

- **Track 1 — Project 1: FRAMEFLOW Application** (Completed)
  - Native C++20 application configured with CMake + Ninja (MSYS2 UCRT64).
  - Opens and cleanly closes a native `FRAMEFLOW` desktop window using GLFW.
- **Next Project:** Track 1 — Project 2: OpenGL Window.

## Quick Build & Run (Windows / MSYS2 UCRT64)

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\bin\FRAMEFLOW.exe
```

See [INSTRUCTIONS.md](INSTRUCTIONS.md) for detailed explanations, Release build commands, and troubleshooting.
