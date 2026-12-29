#include "Video/VideoExporter.hpp"

#include <filesystem>
#include <iostream>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::video;

    // 1. Resolution & FPS manager checks
    ExportSettings settings{};
    settings.resolutionPreset = ResolutionPreset::FHD_1080p;
    settings.fpsPreset = FpsPreset::FPS_60;
    settings.durationSeconds = 2.0f;
    const ExportDimensions fhd = VideoExporter::ResolveDimensions(settings);
    Expect(fhd.width == 1920 && fhd.height == 1080, "1080p resolution check");
    Expect(fhd.fps == 60 && fhd.totalFrames == 120, "60 FPS 2s == 120 frames");

    // 2. End-to-end FFmpeg MP4 export test (short 720p 24fps 0.5s = 12 frames)
    const std::filesystem::path tempMp4 =
        std::filesystem::temp_directory_path() / "frameflow_export_test.mp4";
    std::error_code ec;
    std::filesystem::remove(tempMp4, ec);

    ExportSettings mp4Settings{};
    mp4Settings.resolutionPreset = ResolutionPreset::HD_720p;
    mp4Settings.fpsPreset = FpsPreset::FPS_24;
    mp4Settings.durationSeconds = 0.5f;
    mp4Settings.outputPath = tempMp4.string();

    const bool exported = VideoExporter::ExportToMp4(
        mp4Settings,
        [](int frameIndex, float /*timeSec*/, std::vector<uint8_t>& outRgba) {
            const uint8_t r = static_cast<uint8_t>((frameIndex * 20) % 255);
            const uint8_t g = 90;
            const uint8_t b = 180;
            for (size_t i = 0; i + 3 < outRgba.size(); i += 4) {
                outRgba[i + 0] = r;
                outRgba[i + 1] = g;
                outRgba[i + 2] = b;
                outRgba[i + 3] = 255;
            }
            return true;
        }
    );

    Expect(exported, "VideoExporter::ExportToMp4 succeeds via ffmpeg");
    Expect(std::filesystem::exists(tempMp4), "Exported MP4 file exists on disk");
    Expect(std::filesystem::file_size(tempMp4, ec) > 1024, "Exported MP4 file is non-empty (>1KB)");

    std::filesystem::remove(tempMp4, ec);

    if (gFailures > 0) {
        std::cerr << "[VideoExportTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[VideoExportTests] All video export assertions passed.\n";
    return 0;
}
