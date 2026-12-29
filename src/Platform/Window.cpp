#include "Platform/Window.hpp"
#include "Core/Logger.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <string>
#include <utility>

namespace frameflow::platform {

Window::~Window() {
    Shutdown();
}

bool Window::Initialize(const WindowConfig& config) {
    if (window_ != nullptr) {
        return true;
    }

    glfwSetErrorCallback(OnGlfwError);

    if (glfwInit() != GLFW_TRUE) {
        core::LogError("Platform", "Failed to initialize GLFW.");
        return false;
    }
    glfwInitialized_ = true;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
    if (window_ == nullptr) {
        core::LogError("Platform", "Failed to create GLFW OpenGL 4.5 window.");
        Shutdown();
        return false;
    }

    glfwMakeContextCurrent(window_);

    if (gladLoadGL(glfwGetProcAddress) == 0) {
        core::LogError("Platform", "Failed to initialize GLAD OpenGL loader.");
        Shutdown();
        return false;
    }

    glfwSwapInterval(1);

    int fbWidth = config.width;
    int fbHeight = config.height;
    glfwGetFramebufferSize(window_, &fbWidth, &fbHeight);
    width_ = fbWidth;
    height_ = fbHeight;

    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, OnFramebufferResize);

    return true;
}

void Window::Shutdown() {
    resizeCallback_ = nullptr;

    if (window_ != nullptr) {
        glfwDestroyWindow(window_);
        window_ = nullptr;
    }

    if (glfwInitialized_) {
        glfwTerminate();
        glfwInitialized_ = false;
    }

    width_ = 0;
    height_ = 0;
}

bool Window::ShouldClose() const {
    if (window_ == nullptr) {
        return true;
    }
    return glfwWindowShouldClose(window_) == GLFW_TRUE;
}

void Window::RequestClose() {
    if (window_ != nullptr) {
        glfwSetWindowShouldClose(window_, GLFW_TRUE);
    }
}

void Window::PollEvents(double timeoutSeconds) {
    if (timeoutSeconds > 0.0) {
        glfwWaitEventsTimeout(timeoutSeconds);
    } else {
        glfwPollEvents();
    }
}

void Window::SwapBuffers() const {
    if (window_ != nullptr) {
        glfwSwapBuffers(window_);
    }
}

double Window::GetTimeSeconds() const {
    return glfwGetTime();
}

void Window::SetResizeCallback(ResizeCallback callback) {
    resizeCallback_ = std::move(callback);
}

void Window::OnGlfwError(int errorCode, const char* description) {
    core::LogError(
        "GLFW",
        "Error " + std::to_string(errorCode) + ": " + (description ? description : "Unknown error")
    );
}

void Window::OnFramebufferResize(GLFWwindow* handle, int width, int height) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(handle));
    if (self != nullptr) {
        self->width_ = width;
        self->height_ = height;
        if (self->resizeCallback_) {
            self->resizeCallback_(width, height);
        }
    }
}

}  // namespace frameflow::platform
