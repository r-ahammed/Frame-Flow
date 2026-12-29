#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace frameflow::video {

enum class ResolutionPreset {
    HD_720p = 0,
    FHD_1080p,
    QHD_1440p,
    UHD_4K,
    Vertical_1080x1920
};

enum class FpsPreset {
    FPS_24 = 0,
    FPS_30,
    FPS_60
};

struct ExportSettings {
    ResolutionPreset resolutionPreset = ResolutionPreset::HD_720p;
    FpsPreset fpsPreset = FpsPreset::FPS_30;
    float durationSeconds = 3.0f;
    int crf = 18;
    std::string outputPath = "frameflow_export.mp4";
    std::string optionalAudioPath;
};

struct ExportDimensions {
    int width = 1280;
    int height = 720;
    int fps = 30;
    int totalFrames = 90;
};

enum class RenderJobStatus {
    Queued = 0,
    Rendering,
    Completed,
    Cancelled,
    Failed
};

struct RenderJob {
    uint64_t id = 0;
    ExportSettings settings;
    RenderJobStatus status = RenderJobStatus::Queued;
    int currentFrame = 0;
    int totalFrames = 0;
};

/**
 * @brief Offline frame export manager & FFmpeg MP4 encoder pipe.
 */
class VideoExporter {
public:
    static ExportDimensions ResolveDimensions(const ExportSettings& settings);
    static const char* GetResolutionLabel(ResolutionPreset preset);
    static const char* GetFpsLabel(FpsPreset preset);

    /**
     * @brief Runs an offline frame-by-frame rendercallback(frameIndex, timeSeconds, outRgbaPixels)
     *        and streams frames directly to ffmpeg.exe to produce an MP4 file.
     */
    using RenderFrameCallback = std::function<bool(int frameIndex, float timeSeconds, std::vector<uint8_t>& outRgba)>;
    static bool ExportToMp4(const ExportSettings& settings, const RenderFrameCallback& renderFrame);
};

}  // namespace frameflow::video
