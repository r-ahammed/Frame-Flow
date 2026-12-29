#include "Core/Application.hpp"

int main() {
    frameflow::core::ApplicationConfig config;
    config.title = "FRAMEFLOW";
    config.windowWidth = 1280;
    config.windowHeight = 720;

    frameflow::core::Application app(config);
    return app.Run();
}
