#include "Animation/Animation.hpp"

#include <algorithm>

namespace frameflow::animation {

float AnimationTrack::GetDuration() const {
    return std::max({
        positionChannel.GetDuration(),
        rotationChannel.GetDuration(),
        scaleChannel.GetDuration()
    });
}

AnimationTrack& AnimationClip::AddTrack(scene::ObjectId targetObjectId, const std::string& targetName) {
    if (AnimationTrack* existing = FindTrack(targetObjectId)) {
        return *existing;
    }
    tracks_.push_back(AnimationTrack{targetObjectId, targetName, {}, {}, {}});
    return tracks_.back();
}

AnimationTrack* AnimationClip::FindTrack(scene::ObjectId targetObjectId) {
    for (auto& track : tracks_) {
        if (track.targetObjectId == targetObjectId) {
            return &track;
        }
    }
    return nullptr;
}

float AnimationClip::GetDuration() const {
    float maxDur = 0.0f;
    for (const auto& track : tracks_) {
        maxDur = std::max(maxDur, track.GetDuration());
    }
    return maxDur;
}

}  // namespace frameflow::animation
