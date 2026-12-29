#pragma once

#include "Animation/Animation.hpp"
#include "Renderer/Renderer.hpp"
#include "Scene/Scene.hpp"
#include "Video/Timeline.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace frameflow::ai {

struct StoryBeat {
    std::string beatType;     // Setup, IncitingIncident, Escalation, Climax, Resolution
    std::string description;
    float durationSeconds = 4.0f;
    renderer::VisualStyle style = renderer::VisualStyle::RealisticLit;
    std::string cameraShot;   // WideEstablishing, MediumTracking, CloseUp, Orbit
};

struct StoryPlan {
    int schemaVersion = 1;
    std::string title;
    std::string prompt;
    renderer::VisualStyle primaryStyle = renderer::VisualStyle::RealisticLit;
    std::vector<StoryBeat> beats;
};

/**
 * @brief Converts user prompts into structured Story JSON and populates editable Scene/Timeline/Animation projects.
 */
class StoryGenerator {
public:
    static StoryPlan GeneratePlanFromPrompt(const std::string& prompt);
    static std::string SerializePlanToJson(const StoryPlan& plan);
    static bool DeserializePlanFromJson(std::string_view jsonText, StoryPlan& outPlan);

    static void BuildEditableProjectFromPlan(
        const StoryPlan& plan,
        scene::Scene& outScene,
        video::Timeline& outTimeline,
        animation::AnimationClip& outAnimClip
    );
};

}  // namespace frameflow::ai
