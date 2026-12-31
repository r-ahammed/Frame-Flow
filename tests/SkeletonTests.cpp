#include "Animation/Animation.hpp"
#include "Animation/CharacterEntity.hpp"
#include "Animation/PoseLibrary.hpp"
#include "Animation/Skeleton.hpp"

#include <iostream>
#include <vector>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::animation;
    using namespace frameflow::math;

    Skeleton skel;
    const Mat4 rootBind = Translate(IdentityMat4(), Vec3(0.0f, 1.0f, 0.0f));
    const Mat4 armBind = Translate(IdentityMat4(), Vec3(1.0f, 0.0f, 0.0f));

    const int rootIdx = skel.AddBone("Root", -1, rootBind, glm::inverse(rootBind));
    const int armIdx = skel.AddBone("Arm", rootIdx, armBind, glm::inverse(rootBind * armBind));

    Expect(skel.GetBoneCount() == 2, "Skeleton has 2 bones");
    Expect(skel.FindBoneIndex("Arm") == armIdx, "FindBoneIndex locates Arm");

    // Bind pose should yield identity skinning matrices
    std::vector<Mat4> globals;
    std::vector<Mat4> skinning;
    skel.ComputeBonePalette({}, globals, skinning);
    Expect(NearlyEqual(skinning[0], IdentityMat4(), 1e-4f), "Root bind pose skinning == Identity");
    Expect(NearlyEqual(skinning[1], IdentityMat4(), 1e-4f), "Arm bind pose skinning == Identity");

    // Rotate Root by +90 deg around Z -> Arm global offset moves accordingly
    std::vector<Mat4> poses = {
        rootBind * Rotate(IdentityMat4(), Radians(90.0f), Vec3(0.0f, 0.0f, 1.0f)),
        armBind
    };
    skel.ComputeBonePalette(poses, globals, skinning);
    const Vec4 armWorldPos = globals[1] * Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    Expect(NearlyEqual(armWorldPos, Vec4(0.0f, 2.0f, 0.0f, 1.0f), 1e-4f),
           "Rotating Root +90 deg Z lifts Arm from (1,1,0) to (0,2,0)");

    // Animation Retargeting by part name
    AnimationClip srcClip("Walk");
    auto& leftArm = srcClip.AddTrack(10, "LeftArm");
    leftArm.positionChannel.SetKeyframe(0.0f, Vec3(0.0f, 1.0f, 0.0f));
    leftArm.rotationChannel.SetKeyframe(0.5f, QuatFromAxisAngle(Vec3(1.0f, 0.0f, 0.0f), Radians(45.0f)));

    const std::unordered_map<std::string, frameflow::scene::ObjectId> targetMap = {
        {"LeftArm", 99}
    };
    const AnimationClip retargeted = srcClip.RetargetByPartName(targetMap, 1.5f, "CartoonWalk");
    Expect(retargeted.GetName() == "CartoonWalk", "Retargeted clip preserves custom name");
    Expect(retargeted.GetTracks().size() == 1 && retargeted.GetTracks()[0].targetObjectId == 99,
           "Retargeted track maps LeftArm to target ObjectId 99");
    Expect(NearlyEqual(retargeted.GetTracks()[0].positionChannel.Evaluate(0.0f, Vec3(0.0f)), Vec3(0.0f, 1.5f, 0.0f), 1e-4f),
           "Retargeted position keyframes scale by positionScale");

    // PoseLibrary save, mirror, apply, and keyframe
    PoseLibrary poseLib;
    const CharacterPose wave = PoseLibrary::PresetPose("Wave");
    poseLib.SavePose(wave);
    Expect(poseLib.FindPose("Wave") != nullptr, "PoseLibrary saves and finds Wave pose");

    const CharacterPose mirrored = PoseLibrary::MirrorLeftRight(wave, "WaveLeft");
    Expect(mirrored.eulerDegreesByPart.count("LeftArm") == 1,
           "MirrorLeftRight swaps RightArm to LeftArm");
    Expect(NearlyEqual(mirrored.eulerDegreesByPart.at("LeftArm"), Vec3(-135.0f, 0.0f, -18.0f), 1e-4f),
           "MirrorLeftRight negates Y/Z euler angles");

    frameflow::scene::Scene poseScene;
    const auto leftArmObj = poseScene.CreateObject("LeftArm");
    const std::unordered_map<std::string, frameflow::scene::ObjectId> partIds = {{"LeftArm", leftArmObj}};
    Expect(PoseLibrary::ApplyPoseToScene(mirrored, partIds, poseScene),
           "ApplyPoseToScene applies mirrored pose to SceneObject");
    AnimationClip poseClip("PoseClip");
    PoseLibrary::KeyframePose(mirrored, partIds, 0.5f, poseClip);
    Expect(poseClip.GetTracks().size() == 1, "KeyframePose creates track keyframe");

    // CharacterEntity integration
    frameflow::scene::Scene charScene;
    const auto charRoot = charScene.CreateObject("HeroRoot");
    const auto rightArmObj = charScene.CreateObject("RightArm");
    CharacterEntity hero("Hero", charRoot, {{"RightArm", rightArmObj}});
    Expect(hero.FindPart("RightArm") == rightArmObj, "CharacterEntity locates registered part");
    Expect(hero.ApplyPresetPose(charScene, "Wave"), "CharacterEntity applies Wave preset pose");
    hero.SetExpression(ExpressionPreset::Happy, 0.1f);
    hero.SetWaypoints({Vec3(0.0f, 0.0f, 0.0f), Vec3(4.0f, 0.0f, 0.0f)}, 2.0f, false);
    hero.Update(charScene, 0.5f);
    hero.Update(charScene, 0.5f);
    const auto* rootObj = charScene.FindObject(charRoot);
    Expect(rootObj != nullptr && rootObj->transform.GetPosition().x > 0.5f,
           "CharacterEntity::Update advances locomotion along waypoints");
    Expect(hero.GetFacialController().GetCurrentWeights().mouthSmile > 0.5f,
           "CharacterEntity::Update blends facial expression weights");

    if (gFailures > 0) {
        std::cerr << "[SkeletonTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[SkeletonTests] All skeleton & character rig assertions passed.\n";
    return 0;
}
