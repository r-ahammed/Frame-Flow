#pragma once

#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

#include <vector>

namespace frameflow::animation {

enum class LocomotionState {
    Idle = 0,
    Walk,
    Sprint
};

/**
 * @brief Waypoint-based character locomotion controller with yaw steering,
 *        ground clamping, and Idle/Walk/Sprint state transitions.
 */
class CharacterLocomotion {
public:
    void SetWaypoints(std::vector<math::Vec3> waypoints, bool loop = false);
    void SetSpeed(float unitsPerSecond) noexcept { speed_ = unitsPerSecond; }
    void SetGroundY(float groundY) noexcept { groundY_ = groundY; }

    void Update(scene::Scene& scene, scene::ObjectId characterRootId, float deltaSeconds);

    LocomotionState GetState() const noexcept { return state_; }
    bool HasReachedEnd() const noexcept { return reachedEnd_; }

private:
    std::vector<math::Vec3> waypoints_;
    std::size_t currentIndex_ = 0;
    float speed_ = 2.4f;
    float groundY_ = 0.0f;
    bool loop_ = false;
    bool reachedEnd_ = false;
    LocomotionState state_ = LocomotionState::Idle;
};

}  // namespace frameflow::animation
