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
    glfwSetScrollCallback(window_, OnScroll);

    firstMouseSample_ = true;
    pendingScrollY_ = 0.0f;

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
    firstMouseSample_ = true;
    pendingScrollY_ = 0.0f;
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

InputState Window::PollInputState() {
    InputState state{};
    if (window_ == nullptr) {
        return state;
    }

    state.forward = glfwGetKey(window_, GLFW_KEY_W) == GLFW_PRESS;
    state.backward = glfwGetKey(window_, GLFW_KEY_S) == GLFW_PRESS;
    state.left = glfwGetKey(window_, GLFW_KEY_A) == GLFW_PRESS;
    state.right = glfwGetKey(window_, GLFW_KEY_D) == GLFW_PRESS;
    state.up = glfwGetKey(window_, GLFW_KEY_E) == GLFW_PRESS;
    state.down = glfwGetKey(window_, GLFW_KEY_Q) == GLFW_PRESS;
    state.boost = glfwGetKey(window_, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
    state.reset = glfwGetKey(window_, GLFW_KEY_F) == GLFW_PRESS;

    state.flyLookActive = glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    state.orbitActive = glfwGetMouseButton(window_, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    double mouseX = 0.0;
    double mouseY = 0.0;
    glfwGetCursorPos(window_, &mouseX, &mouseY);
    if (firstMouseSample_) {
        lastMouseX_ = mouseX;
        lastMouseY_ = mouseY;
        firstMouseSample_ = false;
    }

    state.mouseDeltaX = static_cast<float>(mouseX - lastMouseX_);
    state.mouseDeltaY = static_cast<float>(mouseY - lastMouseY_);
    lastMouseX_ = mouseX;
    lastMouseY_ = mouseY;

    state.scrollDeltaY = pendingScrollY_;
    pendingScrollY_ = 0.0f;

    return state;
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

void Window::OnScroll(GLFWwindow* handle, [[maybe_unused]] double xOffset, double yOffset) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(handle));
    if (self != nullptr) {
        self->pendingScrollY_ += static_cast<float>(yOffset);
    }
}

}  // namespace frameflow::platform
