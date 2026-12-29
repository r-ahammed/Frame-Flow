#pragma once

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
 * @brief Manages the native OS window, OpenGL 4.5 context, and event polling via GLFW/GLAD.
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

    /**
     * @brief Initializes GLFW, creates an OpenGL 4.5 Core window, and loads GLAD.
     */
    bool Initialize(const WindowConfig& config);

    /**
     * @brief Destroys the window and terminates GLFW if initialized by this instance.
     */
    void Shutdown();

    bool IsValid() const { return window_ != nullptr; }
    bool ShouldClose() const;
    void RequestClose();

    /**
     * @brief Polls or waits for pending OS/window events. Pass 0.0 for continuous rendering.
     */
    void PollEvents(double timeoutSeconds = 0.0);
    void SwapBuffers() const;
    double GetTimeSeconds() const;

    void SetResizeCallback(ResizeCallback callback);

    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
    GLFWwindow* GetNativeHandle() const { return window_; }

private:
    static void OnGlfwError(int errorCode, const char* description);
    static void OnFramebufferResize(GLFWwindow* handle, int width, int height);

    GLFWwindow* window_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    bool glfwInitialized_ = false;
    ResizeCallback resizeCallback_;
};

}  // namespace frameflow::platform
