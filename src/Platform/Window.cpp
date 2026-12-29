#include "Platform/Window.hpp"

#include <GLFW/glfw3.h>

#include <iostream>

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
        std::cerr << "[Platform] Failed to initialize GLFW.\n";
        return false;
    }
    glfwInitialized_ = true;

    // Project 1 establishes the native window only; OpenGL context setup belongs to Project 2.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window_ = glfwCreateWindow(config.width, config.height, config.title.c_str(), nullptr, nullptr);
    if (window_ == nullptr) {
        std::cerr << "[Platform] Failed to create GLFW window.\n";
        Shutdown();
        return false;
    }

    width_ = config.width;
    height_ = config.height;

    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, OnFramebufferResize);

    return true;
}

void Window::Shutdown() {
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

void Window::OnGlfwError(int errorCode, const char* description) {
    std::cerr << "[GLFW Error " << errorCode << "] " << (description ? description : "Unknown error") << '\n';
}

void Window::OnFramebufferResize(GLFWwindow* handle, int width, int height) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(handle));
    if (self != nullptr) {
        self->width_ = width;
        self->height_ = height;
    }
}

}  // namespace frameflow::platform
