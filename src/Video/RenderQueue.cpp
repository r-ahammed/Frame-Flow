#include "Video/RenderQueue.hpp"

#include <algorithm>

namespace frameflow::video {

std::string RenderQueue::Enqueue(RenderJob job) {
    if (job.id.empty()) {
        job.id = "render-job-" + std::to_string(nextId_++);
    }
    job.status = RenderJobStatus::Pending;
    job.progress = 0.0f;
    job.errorMessage.clear();
    jobs_.push_back(std::move(job));
    return jobs_.back().id;
}

bool RenderQueue::Cancel(const std::string& jobId) {
    RenderJob* job = FindMutable(jobId);
    if (!job || job->status == RenderJobStatus::Completed) {
        return false;
    }
    job->status = RenderJobStatus::Cancelled;
    return true;
}

bool RenderQueue::MarkRunning(const std::string& jobId) {
    RenderJob* job = FindMutable(jobId);
    if (!job || job->status != RenderJobStatus::Pending) {
        return false;
    }
    job->status = RenderJobStatus::Running;
    job->progress = 0.0f;
    return true;
}

bool RenderQueue::UpdateProgress(const std::string& jobId, float progress) {
    RenderJob* job = FindMutable(jobId);
    if (!job || job->status != RenderJobStatus::Running) {
        return false;
    }
    job->progress = std::clamp(progress, 0.0f, 1.0f);
    return true;
}

bool RenderQueue::MarkCompleted(const std::string& jobId) {
    RenderJob* job = FindMutable(jobId);
    if (!job) {
        return false;
    }
    job->status = RenderJobStatus::Completed;
    job->progress = 1.0f;
    return true;
}

bool RenderQueue::MarkFailed(const std::string& jobId, std::string errorMessage) {
    RenderJob* job = FindMutable(jobId);
    if (!job) {
        return false;
    }
    job->status = RenderJobStatus::Failed;
    job->errorMessage = std::move(errorMessage);
    return true;
}

std::optional<std::size_t> RenderQueue::FindNextPendingIndex() const {
    for (std::size_t i = 0; i < jobs_.size(); ++i) {
        if (jobs_[i].status == RenderJobStatus::Pending) {
            return i;
        }
    }
    return std::nullopt;
}

void RenderQueue::ClearFinished() {
    jobs_.erase(
        std::remove_if(jobs_.begin(), jobs_.end(), [](const RenderJob& j) {
            return j.status == RenderJobStatus::Completed ||
                   j.status == RenderJobStatus::Failed ||
                   j.status == RenderJobStatus::Cancelled;
        }),
        jobs_.end());
}

RenderJob* RenderQueue::FindMutable(const std::string& jobId) {
    for (auto& job : jobs_) {
        if (job.id == jobId) {
            return &job;
        }
    }
    return nullptr;
}

}  // namespace frameflow::video
