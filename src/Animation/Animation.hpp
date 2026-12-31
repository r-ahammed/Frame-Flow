#pragma once

#include "Core/Math.hpp"
#include "Scene/SceneObject.hpp"

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

namespace frameflow::animation {

enum class InterpolationMode {
    Step = 0,
    Linear,
    EaseInOut,
    CubicCatmullRom
};

template <typename T>
struct Keyframe {
    float time = 0.0f;
    T value{};
    InterpolationMode interpolation = InterpolationMode::Linear;
};

namespace detail {

inline float ApplyEasing(float t, InterpolationMode mode) {
    const float clamped = std::clamp(t, 0.0f, 1.0f);
    switch (mode) {
        case InterpolationMode::Step:
            return 0.0f;
        case InterpolationMode::Linear:
            return clamped;
        case InterpolationMode::EaseInOut:
            return clamped * clamped * (3.0f - 2.0f * clamped);
        case InterpolationMode::CubicCatmullRom:
            return clamped;
    }
    return clamped;
}

inline math::Vec3 InterpolatePair(const math::Vec3& a, const math::Vec3& b, float t, InterpolationMode mode) {
    if (mode == InterpolationMode::Step) {
        return a;
    }
    return math::Lerp(a, b, ApplyEasing(t, mode));
}

inline math::Quat InterpolatePair(const math::Quat& a, const math::Quat& b, float t, InterpolationMode mode) {
    if (mode == InterpolationMode::Step) {
        return a;
    }
    return math::Slerp(a, b, ApplyEasing(t, mode));
}

inline math::Vec3 CatmullRomVec3(
    const math::Vec3& p0,
    const math::Vec3& p1,
    const math::Vec3& p2,
    const math::Vec3& p3,
    float t
) {
    const float t2 = t * t;
    const float t3 = t2 * t;
    return 0.5f * ((2.0f * p1) +
                   (-p0 + p2) * t +
                   (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 +
                   (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
}

}  // namespace detail

/**
 * @brief Sorted keyframe channel supporting Step, Linear, EaseInOut, and Cubic interpolation.
 */
template <typename T>
class AnimationChannel {
public:
    void SetKeyframe(float time, const T& value, InterpolationMode mode = InterpolationMode::Linear) {
        for (auto& kf : keyframes_) {
            if (std::fabs(kf.time - time) <= 1e-4f) {
                kf.value = value;
                kf.interpolation = mode;
                return;
            }
        }
        keyframes_.push_back({time, value, mode});
        std::sort(keyframes_.begin(), keyframes_.end(), [](const Keyframe<T>& a, const Keyframe<T>& b) {
            return a.time < b.time;
        });
    }

    bool RemoveKeyframeAt(size_t index) {
        if (index >= keyframes_.size()) {
            return false;
        }
        keyframes_.erase(keyframes_.begin() + static_cast<std::ptrdiff_t>(index));
        return true;
    }

    void Clear() { keyframes_.clear(); }
    bool IsEmpty() const { return keyframes_.empty(); }
    size_t GetKeyframeCount() const { return keyframes_.size(); }
    const std::vector<Keyframe<T>>& GetKeyframes() const { return keyframes_; }

    float GetDuration() const {
        return keyframes_.empty() ? 0.0f : keyframes_.back().time;
    }

    T Evaluate(float time, const T& fallback) const {
        if (keyframes_.empty()) {
            return fallback;
        }
        if (keyframes_.size() == 1 || time <= keyframes_.front().time) {
            return keyframes_.front().value;
        }
        if (time >= keyframes_.back().time) {
            return keyframes_.back().value;
        }

        for (size_t i = 0; i + 1 < keyframes_.size(); ++i) {
            const auto& k1 = keyframes_[i];
            const auto& k2 = keyframes_[i + 1];
            if (time >= k1.time && time <= k2.time) {
                const float span = k2.time - k1.time;
                const float t = (span > 1e-6f) ? (time - k1.time) / span : 0.0f;

                if constexpr (std::is_same_v<T, math::Vec3>) {
                    if (k1.interpolation == InterpolationMode::CubicCatmullRom && keyframes_.size() >= 2) {
                        const math::Vec3& p0 = (i > 0) ? keyframes_[i - 1].value : k1.value;
                        const math::Vec3& p3 = (i + 2 < keyframes_.size()) ? keyframes_[i + 2].value : k2.value;
                        return detail::CatmullRomVec3(p0, k1.value, k2.value, p3, std::clamp(t, 0.0f, 1.0f));
                    }
                }
                return detail::InterpolatePair(k1.value, k2.value, t, k1.interpolation);
            }
        }
        return keyframes_.back().value;
    }

private:
    std::vector<Keyframe<T>> keyframes_;
};

/**
 * @brief Animates a SceneObject's position, quaternion rotation, and scale channels.
 */
struct AnimationTrack {
    scene::ObjectId targetObjectId = scene::kInvalidObjectId;
    std::string targetName;

    AnimationChannel<math::Vec3> positionChannel;
    AnimationChannel<math::Quat> rotationChannel;
    AnimationChannel<math::Vec3> scaleChannel;

    float GetDuration() const;
};

/**
 * @brief Reusable collection of AnimationTracks forming a timed animation clip.
 */
class AnimationClip {
public:
    explicit AnimationClip(std::string name = "Clip") : name_(std::move(name)) {}

    const std::string& GetName() const { return name_; }
    void SetName(const std::string& name) { name_ = name; }

    AnimationTrack& AddTrack(scene::ObjectId targetObjectId, const std::string& targetName = "");
    AnimationTrack* FindTrack(scene::ObjectId targetObjectId);
    const std::vector<AnimationTrack>& GetTracks() const { return tracks_; }
    std::vector<AnimationTrack>& GetTracks() { return tracks_; }

    float GetDuration() const;
    void Clear() { tracks_.clear(); }

    /**
     * @brief Retargets tracks from this clip onto another rig by matching track targetName.
     */
    AnimationClip RetargetByPartName(
        const std::unordered_map<std::string, scene::ObjectId>& targetObjectsByPartName,
        float positionScale = 1.0f,
        const std::string& newClipName = ""
    ) const;

private:
    std::string name_;
    std::vector<AnimationTrack> tracks_;
};

}  // namespace frameflow::animation
