#include "Core/Application.hpp"
#include "Core/Logger.hpp"

#include <string>

namespace frameflow::core {

Application::Application(ApplicationConfig config)
    : config_(std::move(config)) {}

Application::~Application() {
    Shutdown();
}

int Application::Run() {
    if (!Initialize()) {
        return 1;
    }

    double lastTime = window_.GetTimeSeconds();
    float rotationAngle = 0.0f;

    while (!window_.ShouldClose()) {
        const double currentTime = window_.GetTimeSeconds();
        const double deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        rotationAngle += static_cast<float>(deltaTime) * 0.9f;

        window_.PollEvents(0.0);

        renderer_.BeginFrame(0.08f, 0.09f, 0.12f, 1.0f);
        renderer_.DrawCube(rotationAngle);

        window_.SwapBuffers();
    }

    Shutdown();
    return 0;
}

bool Application::Initialize() {
    if (initialized_) {
        return true;
    }

    platform::WindowConfig windowConfig;
    windowConfig.title = config_.title;
    windowConfig.width = config_.windowWidth;
    windowConfig.height = config_.windowHeight;

    if (!window_.Initialize(windowConfig)) {
        core::LogError("Core", "Application window initialization failed.");
        return false;
    }

    window_.SetResizeCallback([this](int width, int height) {
        renderer_.SetViewport(width, height);
    });

    if (!renderer_.Initialize(window_.GetWidth(), window_.GetHeight())) {
        core::LogError("Core", "Application renderer initialization failed.");
        window_.Shutdown();
        return false;
    }

    initialized_ = true;
    core::LogInfo(
        "Core",
        "FRAMEFLOW initialized (" + std::to_string(window_.GetWidth()) + "x" +
            std::to_string(window_.GetHeight()) + ")."
    );
    return true;
}

void Application::Shutdown() {
    if (!initialized_) {
        return;
    }

    // Destroy GPU resources before destroying the OpenGL context/window.
    renderer_.Shutdown();
    window_.Shutdown();
    initialized_ = false;
    core::LogInfo("Core", "FRAMEFLOW shut down cleanly.");
}

}  // namespace frameflow::core
