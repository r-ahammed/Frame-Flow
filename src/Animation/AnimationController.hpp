#pragma once

#include "Animation/Animation.hpp"
#include "Scene/Scene.hpp"

namespace frameflow::animation {

enum class PlaybackState {
    Stopped = 0,
    Playing,
    Paused
};

/**
 * @brief Drives real-time and scrubbed evaluation of an AnimationClip against a Scene.
 */
class AnimationController {
public:
    void SetClip(const AnimationClip* clip);
    const AnimationClip* GetClip() const { return clip_; }

    void Play() { state_ = PlaybackState::Playing; }
    void Pause() { state_ = PlaybackState::Paused; }
    void Stop();

    void SetTime(float timeSeconds);
    float GetTime() const { return currentTime_; }
    float GetDuration() const;

    void SetLooping(bool loop) { looping_ = loop; }
    bool IsLooping() const { return looping_; }

    void SetSpeed(float speed) { speed_ = speed; }
    float GetSpeed() const { return speed_; }

    PlaybackState GetState() const { return state_; }

    void Update(scene::Scene& scene, float deltaTime);
    void Evaluate(scene::Scene& scene) const;

private:
    const AnimationClip* clip_ = nullptr;
    PlaybackState state_ = PlaybackState::Stopped;
    float currentTime_ = 0.0f;
    float speed_ = 1.0f;
    bool looping_ = true;
};

}  // namespace frameflow::animation
