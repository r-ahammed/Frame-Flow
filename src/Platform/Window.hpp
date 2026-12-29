#pragma once

#include "Platform/Input.hpp"

#include <functional>
#include <string>

struct GLFWwindow;

namespace frameflow::platform {

struct WindowConfig {
    std::string title = "FRAMEFLOW";
    int width = 1280;
    int height = 720;
};

/**
 * @brief Manages the native OS window, OpenGL 4.5 context, and input/event polling via GLFW/GLAD.
 */
class Window {
public:
    using ResizeCallback = std::function<void(int, int)>;

    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    bool Initialize(const WindowConfig& config);
    void Shutdown();

    bool IsValid() const { return window_ != nullptr; }
    bool ShouldClose() const;
    void RequestClose();

    void PollEvents(double timeoutSeconds = 0.0);
    void SwapBuffers() const;
    double GetTimeSeconds() const;

    /**
     * @brief Samples keyboard/mouse state and consumes per-frame mouse/scroll deltas.
     */
    InputState PollInputState();

    void SetResizeCallback(ResizeCallback callback);

    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
    GLFWwindow* GetNativeHandle() const { return window_; }

private:
    static void OnGlfwError(int errorCode, const char* description);
    static void OnFramebufferResize(GLFWwindow* handle, int width, int height);
    static void OnScroll(GLFWwindow* handle, double xOffset, double yOffset);

    GLFWwindow* window_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    bool glfwInitialized_ = false;
    ResizeCallback resizeCallback_;

    bool firstMouseSample_ = true;
    double lastMouseX_ = 0.0;
    double lastMouseY_ = 0.0;
    float pendingScrollY_ = 0.0f;
};

}  // namespace frameflow::platform
