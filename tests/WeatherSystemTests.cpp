#include "Renderer/WeatherSystem.hpp"

#include <cassert>
#include <iostream>

int main() {
    frameflow::renderer::WeatherSystem weather(512);
    assert(weather.GetState().type == frameflow::renderer::WeatherType::Clear);
    assert(weather.GetActiveParticleCount() == 0);

    weather.SetWeather(frameflow::renderer::WeatherType::Storm, 1.0f);
    for (int i = 0; i < 40; ++i) {
        weather.Update(0.1f, {0.0f, 0.0f, 0.0f});
    }
    assert(weather.GetActiveParticleCount() > 0);
    assert(weather.GetState().wetness > 0.2f);

    frameflow::renderer::RenderEnvironmentSettings env;
    float sunScale = 1.0f;
    float lightningBoost = 0.0f;
    weather.ApplyToEnvironment(env, sunScale, lightningBoost);
    assert(env.fogEnabled);
    assert(env.fogDensity >= 0.055f);

    weather.SetWeather(frameflow::renderer::WeatherType::Clear, 0.0f);
    assert(weather.GetActiveParticleCount() == 0);

    std::cout << "[PASS] WeatherSystemTests passed." << std::endl;
    return 0;
}
