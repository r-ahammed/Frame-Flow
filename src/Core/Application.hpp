#pragma once

#include "Platform/Window.hpp"
#include "Renderer/Renderer.hpp"

#include <string>

namespace frameflow::core {

struct ApplicationConfig {
    std::string title = "FRAMEFLOW";
    int windowWidth = 1280;
    int windowHeight = 720;
    bool exportShowcaseAndExit = false;
    std::string showcaseOutputMp4 = "C:\\Users\\Rayan\\Videos\\test\\1.mp4";
    std::string showcaseProjectDir = "C:\\Users\\Rayan\\Videos\\test\\FRAMEFLOW_TEST_001";
};

/**
 * @brief Top-level FRAMEFLOW application coordinator.
 */
class Application {
public:
    explicit Application(ApplicationConfig config = {});
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    /**
     * @brief Initializes core subsystems, runs the main rendering loop, and shuts down cleanly.
     * @return Process exit code (0 on success, non-zero on initialization failure).
     */
    int Run();

private:
    bool Initialize();
    void Shutdown();

    ApplicationConfig config_;
    platform::Window window_;
    renderer::Renderer renderer_;
    bool initialized_ = false;
};

}  // namespace frameflow::core
