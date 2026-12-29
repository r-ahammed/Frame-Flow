#pragma once

#include <string>

struct GLFWwindow;

namespace frameflow::platform {

struct WindowConfig {
    std::string title = "FRAMEFLOW";
    int width = 1280;
    int height = 720;
};

/**
 * @brief Manages the native OS window lifecycle and event polling via GLFW.
 */
class Window {
public:
    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    /**
     * @brief Initializes GLFW (if needed) and creates the native application window.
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
     * @brief Waits briefly or polls pending OS/window events to avoid busy-waiting.
     */
    void PollEvents(double timeoutSeconds = 0.016);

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
};

}  // namespace frameflow::platform
