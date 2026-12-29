#include "Procedural/BlockCharacter.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::procedural {

namespace {
void ConfigurePart(
    scene::Scene& scene,
    scene::ObjectId id,
    const math::Vec3& position,
    const math::Vec3& scale,
    const math::Vec3& color
) {
    if (auto* obj = scene.FindObject(id)) {
        obj->transform.SetPosition(position);
        obj->transform.SetScale(scale);
        obj->render.meshType = scene::PrimitiveMeshType::Cube;
        obj->render.baseColor = color;
        obj->render.specularStrength = 0.22f;
        obj->render.shininess = 16.0f;
        obj->render.useVertexColor = false;
    }
}

math::Quat EulerDegToQuat(const math::Vec3& deg) {
    return math::QuatFromEulerRadians({
        math::Radians(deg.x),
        math::Radians(deg.y),
        math::Radians(deg.z)
    });
}
}  // namespace

BlockCharacterRig BlockCharacterBuilder::SpawnIntoScene(
    scene::Scene& scene,
    const BlockCharacterAppearance& appearance
) {
    BlockCharacterRig rig;
    rig.rootId = scene.CreateObject(appearance.name);
    if (auto* root = scene.FindObject(rig.rootId)) {
        root->transform.SetPosition(appearance.spawnPosition);
        root->render.meshType = scene::PrimitiveMeshType::None;
    }

    // Standard Minecraft-like proportions in meters (total height ~1.85m)
    rig.torsoId = scene.CreateObject(appearance.name + "_Torso", rig.rootId);
    ConfigurePart(scene, rig.torsoId, {0.0f, 1.05f, 0.0f}, {0.50f, 0.72f, 0.26f}, appearance.torsoColor);

    rig.headId = scene.CreateObject(appearance.name + "_Head", rig.torsoId);
    ConfigurePart(scene, rig.headId, {0.0f, 0.62f, 0.0f}, {0.50f, 0.50f, 0.50f}, appearance.headColor);

    rig.leftArmId = scene.CreateObject(appearance.name + "_LeftArm", rig.torsoId);
    ConfigurePart(scene, rig.leftArmId, {-0.38f, 0.0f, 0.0f}, {0.24f, 0.72f, 0.24f}, appearance.armColor);

    rig.rightArmId = scene.CreateObject(appearance.name + "_RightArm", rig.torsoId);
    ConfigurePart(scene, rig.rightArmId, {0.38f, 0.0f, 0.0f}, {0.24f, 0.72f, 0.24f}, appearance.armColor);

    rig.leftLegId = scene.CreateObject(appearance.name + "_LeftLeg", rig.torsoId);
    ConfigurePart(scene, rig.leftLegId, {-0.13f, -0.72f, 0.0f}, {0.24f, 0.72f, 0.25f}, appearance.legColor);

    rig.rightLegId = scene.CreateObject(appearance.name + "_RightLeg", rig.torsoId);
    ConfigurePart(scene, rig.rightLegId, {0.13f, -0.72f, 0.0f}, {0.24f, 0.72f, 0.25f}, appearance.legColor);

    // Build matching 6-bone Skeleton hierarchy
    const math::Mat4 id = math::IdentityMat4();
    const int torsoBone = rig.skeleton.AddBone("Torso", -1, math::Translate(id, {0.0f, 1.05f, 0.0f}), id);
    rig.skeleton.AddBone("Head", torsoBone, math::Translate(id, {0.0f, 0.62f, 0.0f}), id);
    rig.skeleton.AddBone("LeftArm", torsoBone, math::Translate(id, {-0.38f, 0.0f, 0.0f}), id);
    rig.skeleton.AddBone("RightArm", torsoBone, math::Translate(id, {0.38f, 0.0f, 0.0f}), id);
    rig.skeleton.AddBone("LeftLeg", torsoBone, math::Translate(id, {-0.13f, -0.72f, 0.0f}), id);
    rig.skeleton.AddBone("RightLeg", torsoBone, math::Translate(id, {0.13f, -0.72f, 0.0f}), id);

    return rig;
}

animation::AnimationClip BlockCharacterBuilder::BuildAnimationClip(
    const BlockCharacterRig& rig,
    BlockAnimationPreset preset,
    float durationSeconds
) {
    const float dur = std::max(0.25f, durationSeconds);
    const float half = dur * 0.5f;
    const float q1 = dur * 0.25f;
    const float q3 = dur * 0.75f;

    auto clipName = [&]() -> std::string {
        switch (preset) {
            case BlockAnimationPreset::WalkCycle: return "BlockWalkCycle";
            case BlockAnimationPreset::IdleWave: return "BlockIdleWave";
            case BlockAnimationPreset::MineSwing: return "BlockMineSwing";
            case BlockAnimationPreset::SprintCycle: return "BlockSprintCycle";
        }
        return "BlockClip";
    }();

    animation::AnimationClip clip(clipName);

    auto addSwingTrack = [&](scene::ObjectId id, const std::string& label, float maxAngleDeg, bool invert) {
        auto& track = clip.AddTrack(id, label);
        const float a = invert ? -maxAngleDeg : maxAngleDeg;
        track.rotationChannel.SetKeyframe(0.0f, EulerDegToQuat({0.0f, 0.0f, 0.0f}));
        track.rotationChannel.SetKeyframe(q1, EulerDegToQuat({a, 0.0f, 0.0f}));
        track.rotationChannel.SetKeyframe(half, EulerDegToQuat({0.0f, 0.0f, 0.0f}));
        track.rotationChannel.SetKeyframe(q3, EulerDegToQuat({-a, 0.0f, 0.0f}));
        track.rotationChannel.SetKeyframe(dur, EulerDegToQuat({0.0f, 0.0f, 0.0f}));
    };

    switch (preset) {
        case BlockAnimationPreset::WalkCycle:
            addSwingTrack(rig.leftArmId, "LeftArm", 32.0f, false);
            addSwingTrack(rig.rightArmId, "RightArm", 32.0f, true);
            addSwingTrack(rig.leftLegId, "LeftLeg", 35.0f, true);
            addSwingTrack(rig.rightLegId, "RightLeg", 35.0f, false);
            break;

        case BlockAnimationPreset::SprintCycle:
            addSwingTrack(rig.leftArmId, "LeftArm", 58.0f, false);
            addSwingTrack(rig.rightArmId, "RightArm", 58.0f, true);
            addSwingTrack(rig.leftLegId, "LeftLeg", 55.0f, true);
            addSwingTrack(rig.rightLegId, "RightLeg", 55.0f, false);
            break;

        case BlockAnimationPreset::IdleWave: {
            auto& rightArm = clip.AddTrack(rig.rightArmId, "RightArm");
            rightArm.rotationChannel.SetKeyframe(0.0f, EulerDegToQuat({0.0f, 0.0f, 0.0f}));
            rightArm.rotationChannel.SetKeyframe(q1, EulerDegToQuat({-135.0f, 0.0f, 20.0f}));
            rightArm.rotationChannel.SetKeyframe(half, EulerDegToQuat({-135.0f, 0.0f, -15.0f}));
            rightArm.rotationChannel.SetKeyframe(q3, EulerDegToQuat({-135.0f, 0.0f, 20.0f}));
            rightArm.rotationChannel.SetKeyframe(dur, EulerDegToQuat({0.0f, 0.0f, 0.0f}));
            break;
        }

        case BlockAnimationPreset::MineSwing: {
            auto& rightArm = clip.AddTrack(rig.rightArmId, "RightArm");
            rightArm.rotationChannel.SetKeyframe(0.0f, EulerDegToQuat({-25.0f, 0.0f, 0.0f}));
            rightArm.rotationChannel.SetKeyframe(q1, EulerDegToQuat({-110.0f, 0.0f, 0.0f}));
            rightArm.rotationChannel.SetKeyframe(half, EulerDegToQuat({15.0f, 0.0f, 0.0f}));
            rightArm.rotationChannel.SetKeyframe(q3, EulerDegToQuat({-110.0f, 0.0f, 0.0f}));
            rightArm.rotationChannel.SetKeyframe(dur, EulerDegToQuat({-25.0f, 0.0f, 0.0f}));
            break;
        }
    }

    return clip;
}

}  // namespace frameflow::procedural
