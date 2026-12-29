#include "Video/Timeline.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace frameflow::video {

TrackId Timeline::AddTrack(const std::string& name, TrackType type) {
    TimelineTrack track{};
    track.id = nextTrackId_++;
    track.name = name;
    track.type = type;
    tracks_.push_back(std::move(track));
    return tracks_.back().id;
}

bool Timeline::RemoveTrack(TrackId trackId) {
    const auto it = std::remove_if(tracks_.begin(), tracks_.end(), [trackId](const TimelineTrack& t) {
        return t.id == trackId;
    });
    if (it == tracks_.end()) {
        return false;
    }
    tracks_.erase(it, tracks_.end());
    return true;
}

TimelineTrack* Timeline::FindTrack(TrackId trackId) {
    for (auto& track : tracks_) {
        if (track.id == trackId) return &track;
    }
    return nullptr;
}

const TimelineTrack* Timeline::FindTrack(TrackId trackId) const {
    for (const auto& track : tracks_) {
        if (track.id == trackId) return &track;
    }
    return nullptr;
}

ClipId Timeline::AddClip(TrackId trackId, const std::string& name, float startTime, float duration) {
    TimelineTrack* track = FindTrack(trackId);
    if (track == nullptr || track->locked) {
        return 0;
    }

    TimelineClip clip{};
    clip.id = nextClipId_++;
    clip.name = name;
    clip.startTime = std::max(0.0f, startTime);
    clip.duration = std::max(0.05f, duration);

    if (track->type == TrackType::Animation) {
        clip.colorR = 0.45f;
        clip.colorG = 0.72f;
        clip.colorB = 0.35f;
    } else if (track->type == TrackType::Audio) {
        clip.colorR = 0.85f;
        clip.colorG = 0.55f;
        clip.colorB = 0.25f;
    }

    track->clips.push_back(std::move(clip));
    return track->clips.back().id;
}

bool Timeline::RemoveClip(ClipId clipId) {
    for (auto& track : tracks_) {
        if (track.locked) continue;
        auto it = std::remove_if(track.clips.begin(), track.clips.end(), [clipId](const TimelineClip& c) {
            return c.id == clipId;
        });
        if (it != track.clips.end()) {
            track.clips.erase(it, track.clips.end());
            if (selectedClipId_ == clipId) {
                selectedClipId_ = 0;
            }
            return true;
        }
    }
    return false;
}

bool Timeline::MoveClip(ClipId clipId, float newStartTime) {
    for (auto& track : tracks_) {
        for (auto& clip : track.clips) {
            if (clip.id == clipId) {
                if (track.locked) return false;
                clip.startTime = std::max(0.0f, newStartTime);
                return true;
            }
        }
    }
    return false;
}

bool Timeline::TrimClip(ClipId clipId, float newStartTime, float newDuration) {
    for (auto& track : tracks_) {
        for (auto& clip : track.clips) {
            if (clip.id == clipId) {
                if (track.locked) return false;
                const float clampedStart = std::max(0.0f, newStartTime);
                const float deltaStart = clampedStart - clip.startTime;
                clip.inOffset = std::max(0.0f, clip.inOffset + deltaStart);
                clip.startTime = clampedStart;
                clip.duration = std::max(0.05f, newDuration);
                return true;
            }
        }
    }
    return false;
}

ClipId Timeline::SplitClip(ClipId clipId, float splitTime) {
    for (auto& track : tracks_) {
        for (size_t i = 0; i < track.clips.size(); ++i) {
            auto& clip = track.clips[i];
            if (clip.id == clipId) {
                if (track.locked) return 0;
                const float clipEnd = clip.startTime + clip.duration;
                if (splitTime <= clip.startTime + 0.05f || splitTime >= clipEnd - 0.05f) {
                    return 0;
                }

                const float leftDuration = splitTime - clip.startTime;
                const float rightDuration = clipEnd - splitTime;

                TimelineClip rightClip = clip;
                rightClip.id = nextClipId_++;
                rightClip.name = clip.name + " (R)";
                rightClip.startTime = splitTime;
                rightClip.duration = rightDuration;
                rightClip.inOffset = clip.inOffset + leftDuration;

                clip.duration = leftDuration;
                const ClipId newId = rightClip.id;
                track.clips.push_back(std::move(rightClip));
                return newId;
            }
        }
    }
    return 0;
}

TimelineClip* Timeline::FindClip(ClipId clipId) {
    for (auto& track : tracks_) {
        for (auto& clip : track.clips) {
            if (clip.id == clipId) return &clip;
        }
    }
    return nullptr;
}

const TimelineClip* Timeline::FindClip(ClipId clipId) const {
    for (const auto& track : tracks_) {
        for (const auto& clip : track.clips) {
            if (clip.id == clipId) return &clip;
        }
    }
    return nullptr;
}

void Timeline::SetPlayheadTime(float timeSeconds) {
    playheadTime_ = std::max(0.0f, timeSeconds);
}

void Timeline::StepFrames(int deltaFrames) {
    const float frameDur = 1.0f / std::max(1.0f, fps_);
    SetPlayheadTime(playheadTime_ + static_cast<float>(deltaFrames) * frameDur);
}

void Timeline::SetFps(float fps) {
    fps_ = std::max(1.0f, fps);
}

void Timeline::SetLoopRange(float startSeconds, float endSeconds) {
    loopStart_ = std::max(0.0f, startSeconds);
    loopEnd_ = std::max(loopStart_ + 0.1f, endSeconds);
}

float Timeline::GetTotalDuration() const {
    float maxEnd = 0.0f;
    for (const auto& track : tracks_) {
        for (const auto& clip : track.clips) {
            maxEnd = std::max(maxEnd, clip.startTime + clip.duration);
        }
    }
    return maxEnd;
}

std::string Timeline::FormatTimecode(float timeSeconds) const {
    const float safeTime = std::max(0.0f, timeSeconds);
    const int totalSeconds = static_cast<int>(safeTime);
    const int minutes = totalSeconds / 60;
    const int seconds = totalSeconds % 60;
    const int frames = static_cast<int>(std::fmod(safeTime, 1.0f) * fps_);
    char buf[32]{};
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", minutes, seconds, frames);
    return std::string(buf);
}

}  // namespace frameflow::video
