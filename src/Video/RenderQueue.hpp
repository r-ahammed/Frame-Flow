#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace frameflow::video {

enum class RenderJobStatus {
    Pending,
    Running,
    Completed,
    Failed,
    Cancelled
};

struct RenderJob {
    std::string id;
    std::string projectName;
    std::string outputPath;
    int width = 1280;
    int height = 720;
    int fps = 30;
    double startTime = 0.0;
    double endTime = 5.0;
    RenderJobStatus status = RenderJobStatus::Pending;
    float progress = 0.0f;
    std::string errorMessage;
};

/**
 * @brief FIFO render job queue for offline frame/MP4 export tasks.
 */
class RenderQueue {
public:
    std::string Enqueue(RenderJob job);
    bool Cancel(const std::string& jobId);
    bool MarkRunning(const std::string& jobId);
    bool UpdateProgress(const std::string& jobId, float progress);
    bool MarkCompleted(const std::string& jobId);
    bool MarkFailed(const std::string& jobId, std::string errorMessage);

    std::optional<std::size_t> FindNextPendingIndex() const;
    const std::vector<RenderJob>& GetJobs() const noexcept { return jobs_; }
    void ClearFinished();

private:
    RenderJob* FindMutable(const std::string& jobId);

    std::vector<RenderJob> jobs_;
    std::size_t nextId_ = 1;
};

}  // namespace frameflow::video
