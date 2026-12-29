#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace frameflow::video {

using TrackId = uint64_t;
using ClipId = uint64_t;

enum class TrackType {
    Scene = 0,
    Animation,
    Audio
};

enum class TransitionType {
    None = 0,
    Cut,
    CrossDissolve,
    FadeToBlack
};

struct TimelineClip {
    ClipId id = 0;
    std::string name;
    float startTime = 0.0f;
    float duration = 3.0f;
    float inOffset = 0.0f;

    TransitionType transitionIn = TransitionType::None;
    float transitionDuration = 0.5f;

    std::string assetRef;
    float colorR = 0.28f;
    float colorG = 0.56f;
    float colorB = 0.88f;
};

struct TimelineTrack {
    TrackId id = 0;
    std::string name;
    TrackType type = TrackType::Scene;
    bool muted = false;
    bool soloed = false;
    bool locked = false;
    std::vector<TimelineClip> clips;
};

/**
 * @brief Non-destructive multi-track timeline model supporting trimming, splitting, transitions, and navigation.
 */
class Timeline {
public:
    TrackId AddTrack(const std::string& name, TrackType type);
    bool RemoveTrack(TrackId trackId);
    TimelineTrack* FindTrack(TrackId trackId);
    const TimelineTrack* FindTrack(TrackId trackId) const;

    ClipId AddClip(TrackId trackId, const std::string& name, float startTime, float duration);
    bool RemoveClip(ClipId clipId);
    bool MoveClip(ClipId clipId, float newStartTime);
    bool TrimClip(ClipId clipId, float newStartTime, float newDuration);
    ClipId SplitClip(ClipId clipId, float splitTime);
    TimelineClip* FindClip(ClipId clipId);
    const TimelineClip* FindClip(ClipId clipId) const;

    void SetPlayheadTime(float timeSeconds);
    float GetPlayheadTime() const { return playheadTime_; }

    void StepFrames(int deltaFrames);
    void SetFps(float fps);
    float GetFps() const { return fps_; }

    void SetLoopEnabled(bool enabled) { loopEnabled_ = enabled; }
    bool IsLoopEnabled() const { return loopEnabled_; }
    void SetLoopRange(float startSeconds, float endSeconds);
    float GetLoopStart() const { return loopStart_; }
    float GetLoopEnd() const { return loopEnd_; }

    float GetTotalDuration() const;
    std::string FormatTimecode(float timeSeconds) const;

    std::vector<TimelineTrack>& GetTracks() { return tracks_; }
    const std::vector<TimelineTrack>& GetTracks() const { return tracks_; }

    void SetSelectedClip(ClipId id) { selectedClipId_ = id; }
    ClipId GetSelectedClip() const { return selectedClipId_; }

private:
    std::vector<TimelineTrack> tracks_;
    TrackId nextTrackId_ = 1;
    ClipId nextClipId_ = 1;
    ClipId selectedClipId_ = 0;

    float playheadTime_ = 0.0f;
    float fps_ = 30.0f;
    bool loopEnabled_ = true;
    float loopStart_ = 0.0f;
    float loopEnd_ = 10.0f;
};

}  // namespace frameflow::video
