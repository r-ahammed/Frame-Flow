#include "Core/Application.hpp"

#include <string_view>

int main(int argc, char** argv) {
    frameflow::core::ApplicationConfig config;
    config.title = "FRAMEFLOW";
    config.windowWidth = 1280;
    config.windowHeight = 720;

    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "--export-showcase") {
            config.exportShowcaseAndExit = true;
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                config.showcaseOutputMp4 = argv[++i];
            }
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                config.showcaseProjectDir = argv[++i];
            }
        }
    }

    frameflow::core::Application app(config);
    return app.Run();
}
