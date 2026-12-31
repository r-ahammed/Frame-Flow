#pragma once

#include "Core/Math.hpp"
#include "Scene/Scene.hpp"

#include <string>
#include <vector>

namespace frameflow::animation {

struct InteractiveProp {
    scene::ObjectId objectId = scene::kInvalidObjectId;
    std::string name;
    bool isHeld = false;
    scene::ObjectId holderId = scene::kInvalidObjectId;
    bool isOpen = false;
};

/**
 * @brief Synchronizes character-to-prop interactions: pickup/hold reparenting,
 *        dropping props into world space, and door/chest state toggling.
 */
class CharacterInteractionSystem {
public:
    void RegisterProp(scene::ObjectId objectId, std::string name);

    bool PickupProp(
        scene::Scene& scene,
        scene::ObjectId propId,
        scene::ObjectId handObjectId,
        const math::Vec3& holdOffset = {0.0f, -0.25f, 0.25f}
    );

    bool DropProp(
        scene::Scene& scene,
        scene::ObjectId propId,
        const math::Vec3& worldDropPos
    );

    bool ToggleDoorOrChest(
        scene::Scene& scene,
        scene::ObjectId propId,
        float openYawDegrees = 90.0f
    );

    const InteractiveProp* FindProp(scene::ObjectId propId) const;
    const std::vector<InteractiveProp>& GetProps() const noexcept { return props_; }

private:
    InteractiveProp* FindMutable(scene::ObjectId propId);

    std::vector<InteractiveProp> props_;
};

}  // namespace frameflow::animation
