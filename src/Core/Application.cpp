#include "Core/Application.hpp"

#include <iostream>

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

    while (!window_.ShouldClose()) {
        window_.PollEvents(0.016);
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
        std::cerr << "[Core] Application initialization failed.\n";
        return false;
    }

    initialized_ = true;
    std::cout << "[Core] FRAMEFLOW initialized (" << window_.GetWidth() << "x" << window_.GetHeight() << ").\n";
    return true;
}

void Application::Shutdown() {
    if (!initialized_) {
        return;
    }

    window_.Shutdown();
    initialized_ = false;
    std::cout << "[Core] FRAMEFLOW shut down cleanly.\n";
}

}  // namespace frameflow::core
