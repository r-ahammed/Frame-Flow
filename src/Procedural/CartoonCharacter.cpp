#include "Procedural/CartoonCharacter.hpp"

#include <algorithm>

namespace frameflow::procedural {

namespace {
void ConfigureCartoonPart(
    scene::Scene& scene,
    scene::ObjectId id,
    scene::PrimitiveMeshType meshType,
    const math::Vec3& pos,
    const math::Vec3& scale,
    const math::Vec3& color
) {
    if (auto* obj = scene.FindObject(id)) {
        obj->transform.SetPosition(pos);
        obj->transform.SetScale(scale);
        obj->render.meshType = meshType;
        obj->render.baseColor = color;
        obj->render.specularStrength = 0.45f;
        obj->render.shininess = 24.0f;
        obj->render.useVertexColor = false;
    }
}

math::Quat DegQuat(float x, float y, float z) {
    return math::QuatFromEulerRadians({math::Radians(x), math::Radians(y), math::Radians(z)});
}
}  // namespace

CartoonCharacterRig CartoonCharacterBuilder::SpawnIntoScene(
    scene::Scene& scene,
    const std::string& name,
    const math::Vec3& spawnPosition
) {
    CartoonCharacterRig rig;
    rig.rootId = scene.CreateObject(name);
    if (auto* root = scene.FindObject(rig.rootId)) {
        root->transform.SetPosition(spawnPosition);
        root->render.meshType = scene::PrimitiveMeshType::None;
    }

    // Exaggerated cartoon proportions: compact torso + oversized expressive sphere head
    rig.torsoId = scene.CreateObject(name + "_Torso", rig.rootId);
    ConfigureCartoonPart(scene, rig.torsoId, scene::PrimitiveMeshType::Sphere,
                         {0.0f, 0.95f, 0.0f}, {0.58f, 0.68f, 0.42f}, {0.95f, 0.36f, 0.22f});

    rig.headId = scene.CreateObject(name + "_Head", rig.torsoId);
    ConfigureCartoonPart(scene, rig.headId, scene::PrimitiveMeshType::Sphere,
                         {0.0f, 0.85f, 0.0f}, {0.80f, 0.78f, 0.78f}, {1.0f, 0.82f, 0.66f});

    rig.leftArmId = scene.CreateObject(name + "_LeftArm", rig.torsoId);
    ConfigureCartoonPart(scene, rig.leftArmId, scene::PrimitiveMeshType::Sphere,
                         {-0.48f, 0.05f, 0.0f}, {0.22f, 0.62f, 0.22f}, {0.24f, 0.62f, 0.96f});

    rig.rightArmId = scene.CreateObject(name + "_RightArm", rig.torsoId);
    ConfigureCartoonPart(scene, rig.rightArmId, scene::PrimitiveMeshType::Sphere,
                         {0.48f, 0.05f, 0.0f}, {0.22f, 0.62f, 0.22f}, {0.24f, 0.62f, 0.96f});

    rig.leftLegId = scene.CreateObject(name + "_LeftLeg", rig.torsoId);
    ConfigureCartoonPart(scene, rig.leftLegId, scene::PrimitiveMeshType::Sphere,
                         {-0.18f, -0.65f, 0.0f}, {0.26f, 0.58f, 0.28f}, {0.20f, 0.26f, 0.54f});

    rig.rightLegId = scene.CreateObject(name + "_RightLeg", rig.torsoId);
    ConfigureCartoonPart(scene, rig.rightLegId, scene::PrimitiveMeshType::Sphere,
                         {0.18f, -0.65f, 0.0f}, {0.26f, 0.58f, 0.28f}, {0.20f, 0.26f, 0.54f});

    const math::Mat4 id = math::IdentityMat4();
    const int torsoBone = rig.skeleton.AddBone("Torso", -1, math::Translate(id, {0.0f, 0.95f, 0.0f}), id);
    rig.skeleton.AddBone("Head", torsoBone, math::Translate(id, {0.0f, 0.85f, 0.0f}), id);
    rig.skeleton.AddBone("LeftArm", torsoBone, math::Translate(id, {-0.48f, 0.05f, 0.0f}), id);
    rig.skeleton.AddBone("RightArm", torsoBone, math::Translate(id, {0.48f, 0.05f, 0.0f}), id);
    rig.skeleton.AddBone("LeftLeg", torsoBone, math::Translate(id, {-0.18f, -0.65f, 0.0f}), id);
    rig.skeleton.AddBone("RightLeg", torsoBone, math::Translate(id, {0.18f, -0.65f, 0.0f}), id);

    return rig;
}

animation::AnimationClip CartoonCharacterBuilder::BuildAnimationClip(
    const CartoonCharacterRig& rig,
    CartoonAnimationPreset preset,
    float durationSeconds
) {
    const float dur = std::max(0.25f, durationSeconds);
    const float q1 = dur * 0.25f;
    const float half = dur * 0.5f;
    const float q3 = dur * 0.75f;

    const char* name = "CartoonClip";
    switch (preset) {
        case CartoonAnimationPreset::BouncyWalk: name = "CartoonBouncyWalk"; break;
        case CartoonAnimationPreset::ComedicJump: name = "CartoonComedicJump"; break;
        case CartoonAnimationPreset::VictoryDance: name = "CartoonVictoryDance"; break;
    }

    animation::AnimationClip clip(name);
    auto& torsoTrack = clip.AddTrack(rig.torsoId, "Torso");

    switch (preset) {
        case CartoonAnimationPreset::BouncyWalk: {
            torsoTrack.positionChannel.SetKeyframe(0.0f, {0.0f, 0.95f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(q1, {0.0f, 1.12f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(half, {0.0f, 0.95f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(q3, {0.0f, 1.12f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(dur, {0.0f, 0.95f, 0.0f}, animation::InterpolationMode::EaseInOut);

            torsoTrack.scaleChannel.SetKeyframe(0.0f, {0.64f, 0.60f, 0.44f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(q1, {0.54f, 0.76f, 0.40f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(half, {0.64f, 0.60f, 0.44f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(dur, {0.64f, 0.60f, 0.44f}, animation::InterpolationMode::EaseInOut);
            break;
        }

        case CartoonAnimationPreset::ComedicJump: {
            torsoTrack.positionChannel.SetKeyframe(0.0f, {0.0f, 0.95f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(q1, {0.0f, 0.78f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(half, {0.0f, 2.35f, 0.0f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.positionChannel.SetKeyframe(dur, {0.0f, 0.95f, 0.0f}, animation::InterpolationMode::EaseInOut);

            torsoTrack.scaleChannel.SetKeyframe(0.0f, {0.58f, 0.68f, 0.42f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(q1, {0.74f, 0.50f, 0.52f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(half, {0.48f, 0.88f, 0.36f}, animation::InterpolationMode::EaseInOut);
            torsoTrack.scaleChannel.SetKeyframe(dur, {0.58f, 0.68f, 0.42f}, animation::InterpolationMode::EaseInOut);
            break;
        }

        case CartoonAnimationPreset::VictoryDance: {
            torsoTrack.rotationChannel.SetKeyframe(0.0f, DegQuat(0.0f, 0.0f, 0.0f));
            torsoTrack.rotationChannel.SetKeyframe(q1, DegQuat(0.0f, 25.0f, 12.0f));
            torsoTrack.rotationChannel.SetKeyframe(half, DegQuat(0.0f, 0.0f, 0.0f));
            torsoTrack.rotationChannel.SetKeyframe(q3, DegQuat(0.0f, -25.0f, -12.0f));
            torsoTrack.rotationChannel.SetKeyframe(dur, DegQuat(0.0f, 0.0f, 0.0f));
            break;
        }
    }

    return clip;
}

}  // namespace frameflow::procedural
