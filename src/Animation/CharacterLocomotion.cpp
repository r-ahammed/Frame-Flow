#include "Animation/CharacterLocomotion.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::animation {

void CharacterLocomotion::SetWaypoints(std::vector<math::Vec3> waypoints, bool loop) {
    waypoints_ = std::move(waypoints);
    currentIndex_ = 0;
    loop_ = loop;
    reachedEnd_ = waypoints_.empty();
    state_ = waypoints_.empty() ? LocomotionState::Idle : (speed_ >= 4.5f ? LocomotionState::Sprint : LocomotionState::Walk);
}

void CharacterLocomotion::Update(scene::Scene& scene, scene::ObjectId characterRootId, float deltaSeconds) {
    if (deltaSeconds <= 0.0f || waypoints_.empty() || reachedEnd_) {
        state_ = LocomotionState::Idle;
        return;
    }

    auto* obj = scene.FindObject(characterRootId);
    if (obj == nullptr) {
        state_ = LocomotionState::Idle;
        return;
    }

    const math::Vec3 pos = obj->transform.GetPosition();
    const math::Vec3 target = waypoints_[currentIndex_];
    const math::Vec3 delta = {target.x - pos.x, 0.0f, target.z - pos.z};
    const float dist = math::Length(delta);

    const float step = std::max(0.0f, speed_) * deltaSeconds;
    if (dist <= std::max(0.05f, step)) {
        obj->transform.SetPosition({target.x, groundY_, target.z});
        if (currentIndex_ + 1 < waypoints_.size()) {
            ++currentIndex_;
        } else if (loop_) {
            currentIndex_ = 0;
        } else {
            reachedEnd_ = true;
            state_ = LocomotionState::Idle;
            return;
        }
    } else {
        const math::Vec3 dir = delta / dist;
        obj->transform.SetPosition({pos.x + dir.x * step, groundY_, pos.z + dir.z * step});
        const float yawDeg = math::Degrees(std::atan2(dir.x, dir.z));
        auto rot = obj->transform.GetRotationDegrees();
        rot.y = yawDeg;
        obj->transform.SetRotationDegrees(rot);
        state_ = (speed_ >= 4.5f) ? LocomotionState::Sprint : LocomotionState::Walk;
    }
}

}  // namespace frameflow::animation
