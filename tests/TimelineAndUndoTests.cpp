#include "Core/CommandHistory.hpp"
#include "Core/Math.hpp"
#include "Video/Timeline.hpp"

#include <iostream>
#include <memory>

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
    using namespace frameflow::core;
    using namespace frameflow::math;
    using namespace frameflow::video;

    // 1. Multi-track timeline, trimming, splitting, navigation
    Timeline tl;
    tl.SetFps(30.0f);
    const TrackId sceneTrack = tl.AddTrack("Camera / Scene", TrackType::Scene);
    const TrackId animTrack = tl.AddTrack("Sphere Animation", TrackType::Animation);
    const TrackId audioTrack = tl.AddTrack("Soundtrack", TrackType::Audio);
    Expect(tl.GetTracks().size() == 3, "Timeline has 3 tracks");

    const ClipId c1 = tl.AddClip(sceneTrack, "IntroShot", 0.0f, 6.0f);
    Expect(c1 != 0, "AddClip returns valid ClipId");
    Expect(NearlyEqual(tl.GetTotalDuration(), 6.0f, 1e-4f), "Total duration is 6.0s");

    // Split IntroShot at 2.5s -> 2.5s left + 3.5s right
    const ClipId c2 = tl.SplitClip(c1, 2.5f);
    Expect(c2 != 0, "SplitClip creates right-hand clip");
    Expect(NearlyEqual(tl.FindClip(c1)->duration, 2.5f, 1e-4f), "Left clip duration == 2.5s");
    Expect(NearlyEqual(tl.FindClip(c2)->startTime, 2.5f, 1e-4f), "Right clip starts at 2.5s");
    Expect(NearlyEqual(tl.FindClip(c2)->inOffset, 2.5f, 1e-4f), "Right clip inOffset == 2.5s");

    // Non-destructive trim
    Expect(tl.TrimClip(c1, 0.5f, 2.0f), "TrimClip adjusts start and duration");
    Expect(NearlyEqual(tl.FindClip(c1)->inOffset, 0.5f, 1e-4f), "TrimClip advances inOffset");

    // Frame stepping & timecode
    tl.SetPlayheadTime(1.0f);
    tl.StepFrames(15);  // +0.5s at 30fps
    Expect(NearlyEqual(tl.GetPlayheadTime(), 1.5f, 1e-4f), "StepFrames(15) at 30fps == 1.5s");
    Expect(tl.FormatTimecode(62.5f) == "01:02:15", "FormatTimecode(62.5s) == 01:02:15");

    (void)animTrack;
    (void)audioTrack;

    // 2. Undo / Redo CommandHistory
    CommandHistory history;
    int value = 10;
    history.Execute(std::make_unique<LambdaCommand>(
        "SetValue25",
        [&]() { value = 25; },
        [&]() { value = 10; }
    ));
    Expect(value == 25, "CommandHistory::Execute runs command");
    Expect(history.Undo() && value == 10, "CommandHistory::Undo reverts state");
    Expect(history.Redo() && value == 25, "CommandHistory::Redo reapplies state");

    if (gFailures > 0) {
        std::cerr << "[TimelineAndUndoTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[TimelineAndUndoTests] All timeline & undo/redo assertions passed.\n";
    return 0;
}
