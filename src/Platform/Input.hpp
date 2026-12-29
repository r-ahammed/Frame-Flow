#pragma once

namespace frameflow::platform {

struct InputState {
    bool forward = false;   // W
    bool backward = false;  // S
    bool left = false;      // A
    bool right = false;     // D
    bool up = false;        // E
    bool down = false;      // Q
    bool boost = false;     // Left Shift
    bool reset = false;     // F

    bool flyLookActive = false;   // Right mouse button
    bool orbitActive = false;     // Left mouse button

    float mouseDeltaX = 0.0f;
    float mouseDeltaY = 0.0f;
    float scrollDeltaY = 0.0f;
};

}  // namespace frameflow::platform
