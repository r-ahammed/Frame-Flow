#include "Animation/FacialExpression.hpp"
#include "Animation/AnimationController.hpp"
#include "Scene/Scene.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace frameflow::animation;

    // 1. FacialExpressionController smooth blend & auto-blink
    {
        FacialExpressionController face;
        face.SetAutoBlink(true, 1.0f);
        face.SetTargetPreset(ExpressionPreset::Happy, 0.2f);
        face.Update(0.2f);
        assert(face.GetCurrentWeights().mouthSmile > 0.85f);

        face.SetTargetPreset(ExpressionPreset::Angry, 0.2f);
        face.Update(0.2f);
        assert(face.GetCurrentWeights().browTilt < -0.8f);
    }

    // 2. StylizedActionBuilder clip evaluation
    {
        frameflow::scene::Scene scene;
        const auto heroId = scene.CreateObject("AnimeHero");
        const auto jumpClip = StylizedActionBuilder::BuildActionClip(
            heroId, "AnimeHero", StylizedActionType::JumpArc, {0.0f, 0.0f, 0.0f}, 1.0f);

        AnimationController ctrl;
        ctrl.SetClip(&jumpClip);
        ctrl.Play();
        ctrl.Update(scene, 0.5f);

        const auto* hero = scene.FindObject(heroId);
        assert(hero != nullptr);
        assert(hero->transform.GetPosition().y > 1.5f);
        (void)hero;
    }

    // 3. FacialAnimationTrack timeline lip-sync & emotion evaluation
    {
        FacialAnimationTrack faceTrack;
        faceTrack.AddKeyframe(0.0f, ExpressionPreset::Happy);
        faceTrack.AddDialogueWindow(1.0f, 2.5f, ExpressionPreset::Speaking);

        assert(faceTrack.EvaluateAt(0.5f).mouthSmile > 0.8f);
        const auto speechWeights = faceTrack.EvaluateAt(1.25f, 6.0f);
        assert(speechWeights.mouthOpen >= 0.15f);
        (void)speechWeights;
        assert(faceTrack.EvaluateAt(3.0f).mouthOpen < 0.05f);
    }

    std::cout << "[PASS] FacialExpressionTests passed." << std::endl;
    return 0;
}
