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

AnimationClip AnimationClip::RetargetByPartName(
    const std::unordered_map<std::string, scene::ObjectId>& targetObjectsByPartName,
    float positionScale,
    const std::string& newClipName
) const {
    AnimationClip out(newClipName.empty() ? (name_ + "_Retargeted") : newClipName);
    for (const auto& src : tracks_) {
        const auto it = targetObjectsByPartName.find(src.targetName);
        if (it == targetObjectsByPartName.end() || it->second == scene::kInvalidObjectId) {
            continue;
        }
        auto& dst = out.AddTrack(it->second, src.targetName);
        for (const auto& kf : src.positionChannel.GetKeyframes()) {
            dst.positionChannel.SetKeyframe(kf.time, kf.value * positionScale, kf.interpolation);
        }
        for (const auto& kf : src.rotationChannel.GetKeyframes()) {
            dst.rotationChannel.SetKeyframe(kf.time, kf.value, kf.interpolation);
        }
        for (const auto& kf : src.scaleChannel.GetKeyframes()) {
            dst.scaleChannel.SetKeyframe(kf.time, kf.value, kf.interpolation);
        }
    }
    return out;
}

}  // namespace frameflow::animation
