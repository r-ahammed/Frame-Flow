#pragma once

#include "Core/Math.hpp"

namespace frameflow::renderer {

struct DirectionalLight {
    math::Vec3 direction{-0.4f, -1.0f, -0.35f};
    math::Vec3 color{1.0f, 0.96f, 0.90f};
    float intensity = 1.0f;
    float ambientStrength = 0.20f;
};

struct PointLight {
    math::Vec3 position{2.2f, 2.2f, 2.4f};
    math::Vec3 color{0.45f, 0.72f, 1.0f};
    float intensity = 1.5f;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

}  // namespace frameflow::renderer
