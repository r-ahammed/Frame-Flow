#include "AI/StoryGenerator.hpp"

#include <iostream>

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
    using namespace frameflow::ai;
    using namespace frameflow::animation;
    using namespace frameflow::renderer;
    using namespace frameflow::scene;
    using namespace frameflow::video;

    // 1. Prompt -> StoryPlan (Minecraft style inference + 5 narrative beats)
    const StoryPlan plan = StoryGenerator::GeneratePlanFromPrompt(
        "Minecraft survival story: escaping a cave at night"
    );
    Expect(plan.primaryStyle == VisualStyle::MinecraftVoxel, "Prompt infers MinecraftVoxel style");
    Expect(plan.beats.size() == 5, "StoryPlan generates 5 narrative beats");

    // 2. Story JSON round-trip
    const std::string jsonStr = StoryGenerator::SerializePlanToJson(plan);
    StoryPlan roundTrip;
    Expect(StoryGenerator::DeserializePlanFromJson(jsonStr, roundTrip), "Story JSON deserializes");
    Expect(roundTrip.beats.size() == 5 && roundTrip.primaryStyle == VisualStyle::MinecraftVoxel,
           "Story JSON preserves beats and style");

    // 3. Text-to-Scene editable project population
    Scene scene;
    Timeline timeline;
    AnimationClip animClip;
    StoryGenerator::BuildEditableProjectFromPlan(roundTrip, scene, timeline, animClip);

    Expect(scene.GetObjectCount() >= 10, "Generated scene has procedural environment & articulated character rig");
    Expect(scene.FindObjectByName("CampfireLogA") != nullptr, "Minecraft survival prompt assigns SurvivalCamp props");
    Expect(timeline.GetTracks().size() == 3, "Generated timeline has Scene/Animation/Audio tracks");
    Expect(timeline.GetTotalDuration() > 15.0f, "Generated timeline spans all story beats");
    Expect(animClip.GetTracks().size() >= 2, "Generated animation clip has limb + root keyframes");

    if (gFailures > 0) {
        std::cerr << "[StoryGeneratorTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[StoryGeneratorTests] All AI story & text-to-scene assertions passed.\n";
    return 0;
}
