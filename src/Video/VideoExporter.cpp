#include "Video/VideoExporter.hpp"
#include "Core/Logger.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace frameflow::video {

ExportDimensions VideoExporter::ResolveDimensions(const ExportSettings& settings) {
    ExportDimensions dim{};
    switch (settings.resolutionPreset) {
        case ResolutionPreset::HD_720p:
            dim.width = 1280;
            dim.height = 720;
            break;
        case ResolutionPreset::FHD_1080p:
            dim.width = 1920;
            dim.height = 1080;
            break;
        case ResolutionPreset::QHD_1440p:
            dim.width = 2560;
            dim.height = 1440;
            break;
        case ResolutionPreset::UHD_4K:
            dim.width = 3840;
            dim.height = 2160;
            break;
        case ResolutionPreset::Vertical_1080x1920:
            dim.width = 1080;
            dim.height = 1920;
            break;
    }

    switch (settings.fpsPreset) {
        case FpsPreset::FPS_24:
            dim.fps = 24;
            break;
        case FpsPreset::FPS_30:
            dim.fps = 30;
            break;
        case FpsPreset::FPS_60:
            dim.fps = 60;
            break;
    }

    const float safeDuration = std::max(0.1f, settings.durationSeconds);
    dim.totalFrames = std::max(1, static_cast<int>(std::round(safeDuration * static_cast<float>(dim.fps))));
    return dim;
}

const char* VideoExporter::GetResolutionLabel(ResolutionPreset preset) {
    switch (preset) {
        case ResolutionPreset::HD_720p: return "1280x720 (720p)";
        case ResolutionPreset::FHD_1080p: return "1920x1080 (1080p)";
        case ResolutionPreset::QHD_1440p: return "2560x1440 (1440p)";
        case ResolutionPreset::UHD_4K: return "3840x2160 (4K)";
        case ResolutionPreset::Vertical_1080x1920: return "1080x1920 (9:16 Vertical)";
    }
    return "1280x720 (720p)";
}

const char* VideoExporter::GetFpsLabel(FpsPreset preset) {
    switch (preset) {
        case FpsPreset::FPS_24: return "24 FPS";
        case FpsPreset::FPS_30: return "30 FPS";
        case FpsPreset::FPS_60: return "60 FPS";
    }
    return "30 FPS";
}

bool VideoExporter::ExportToMp4(const ExportSettings& settings, const RenderFrameCallback& renderFrame) {
    if (!renderFrame || settings.outputPath.empty()) {
        core::LogError("Video", "ExportToMp4 called with invalid callback or empty output path.");
        return false;
    }

    const ExportDimensions dim = ResolveDimensions(settings);
    const int clampedCrf = std::clamp(settings.crf, 0, 51);

    std::string cmd =
        "ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s " +
        std::to_string(dim.width) + "x" + std::to_string(dim.height) +
        " -r " + std::to_string(dim.fps) + " -i - ";

    if (!settings.optionalAudioPath.empty()) {
        cmd += "-i \"" + settings.optionalAudioPath + "\" -c:a aac -shortest ";
    }

    cmd += "-vf vflip -c:v libx264 -pix_fmt yuv420p -crf " + std::to_string(clampedCrf) +
           " -movflags +faststart \"" + settings.outputPath + "\"";

#ifdef _WIN32
    FILE* pipe = _popen(cmd.c_str(), "wb");
#else
    FILE* pipe = popen(cmd.c_str(), "w");
#endif

    if (pipe == nullptr) {
        core::LogError("Video", "Failed to launch ffmpeg process.");
        return false;
    }

    const size_t expectedBytes = static_cast<size_t>(dim.width) * static_cast<size_t>(dim.height) * 4u;
    std::vector<uint8_t> frameRgba(expectedBytes, 0);

    bool ok = true;
    for (int frame = 0; frame < dim.totalFrames; ++frame) {
        const float timeSec = static_cast<float>(frame) / static_cast<float>(dim.fps);
        if (!renderFrame(frame, timeSec, frameRgba) || frameRgba.size() != expectedBytes) {
            core::LogError("Video", "RenderFrameCallback failed at frame " + std::to_string(frame));
            ok = false;
            break;
        }

        const size_t written = std::fwrite(frameRgba.data(), 1, expectedBytes, pipe);
        if (written != expectedBytes) {
            core::LogError("Video", "Failed writing frame bytes to ffmpeg pipe.");
            ok = false;
            break;
        }
    }

#ifdef _WIN32
    const int exitCode = _pclose(pipe);
#else
    const int exitCode = pclose(pipe);
#endif

    if (exitCode != 0) {
        core::LogError("Video", "ffmpeg exited with non-zero code: " + std::to_string(exitCode));
        return false;
    }

    if (ok) {
        core::LogInfo("Video", "Exported MP4 successfully: " + settings.outputPath);
    }
    return ok;
}

}  // namespace frameflow::video
