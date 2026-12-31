#include "Renderer/WeatherSystem.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::renderer {

WeatherSystem::WeatherSystem(std::size_t maxParticles)
    : particles_(maxParticles) {
    SetWeather(WeatherType::Clear, 0.0f);
}

void WeatherSystem::SetWeather(WeatherType type, float intensity) {
    state_.type = type;
    state_.intensity = std::clamp(intensity, 0.0f, 1.0f);
    if (type != WeatherType::Storm) {
        state_.lightningFlash = 0.0f;
    }
    SyncEmitterConfig({0.0f, 0.0f, 0.0f});
    if (type == WeatherType::Clear || state_.intensity <= 0.001f) {
        particles_.Clear();
    }
}

void WeatherSystem::Update(float deltaSeconds, const math::Vec3& focusCenter) {
    if (deltaSeconds <= 0.0f) {
        return;
    }

    const float targetWetness = (state_.type == WeatherType::Rain || state_.type == WeatherType::Storm)
        ? state_.intensity
        : 0.0f;
    const float wetnessRate = (targetWetness > state_.wetness) ? 0.35f : 0.15f;
    state_.wetness += (targetWetness - state_.wetness) * std::min(1.0f, deltaSeconds * wetnessRate);

    if (state_.type == WeatherType::Storm && state_.intensity > 0.1f) {
        stormClock_ += deltaSeconds;
        state_.lightningFlash = std::max(0.0f, state_.lightningFlash - deltaSeconds * 3.8f);
        if (stormClock_ >= nextLightningTime_) {
            state_.lightningFlash = 1.0f * state_.intensity;
            stormClock_ = 0.0f;
            nextLightningTime_ = 2.8f + std::fmod(nextLightningTime_ * 1.37f, 3.5f);
        }
    } else {
        state_.lightningFlash = 0.0f;
    }

    SyncEmitterConfig(focusCenter);
    particles_.Update(deltaSeconds);
}

void WeatherSystem::ApplyToEnvironment(
    RenderEnvironmentSettings& env,
    float& outSunScale,
    float& outLightningAmbientBoost
) const {
    outSunScale = 1.0f;
    outLightningAmbientBoost = 0.0f;

    switch (state_.type) {
        case WeatherType::Clear:
            break;
        case WeatherType::Rain:
            env.fogEnabled = true;
            env.fogDensity = std::max(env.fogDensity, 0.035f + 0.035f * state_.intensity);
            outSunScale = 1.0f - 0.35f * state_.intensity;
            break;
        case WeatherType::Storm:
            env.fogEnabled = true;
            env.fogDensity = std::max(env.fogDensity, 0.055f + 0.045f * state_.intensity);
            outSunScale = 1.0f - 0.55f * state_.intensity + state_.lightningFlash * 0.9f;
            outLightningAmbientBoost = state_.lightningFlash * 0.55f;
            break;
        case WeatherType::Snow:
            env.fogEnabled = true;
            env.fogDensity = std::max(env.fogDensity, 0.03f + 0.03f * state_.intensity);
            outSunScale = 1.0f - 0.2f * state_.intensity;
            break;
        case WeatherType::Ash:
            env.fogEnabled = true;
            env.fogDensity = std::max(env.fogDensity, 0.045f + 0.04f * state_.intensity);
            outSunScale = 1.0f - 0.45f * state_.intensity;
            break;
    }
}

void WeatherSystem::SyncEmitterConfig(const math::Vec3& focusCenter) {
    if (state_.type == WeatherType::Clear || state_.intensity <= 0.001f) {
        ParticleEmitterConfig cfg;
        cfg.active = false;
        cfg.emitRate = 0.0f;
        particles_.SetConfig(cfg);
        return;
    }

    ParticlePreset preset = ParticlePreset::Rain;
    if (state_.type == WeatherType::Snow) preset = ParticlePreset::Snow;
    else if (state_.type == WeatherType::Ash) preset = ParticlePreset::Ash;

    ParticleEmitterConfig cfg = ParticleEmitterConfig::FromPreset(preset);
    cfg.origin = focusCenter + math::Vec3{0.0f, 9.0f, 0.0f};
    cfg.baseVelocity += state_.windVelocity;
    if (state_.type == WeatherType::Storm) {
        cfg.emitRate *= 1.6f * state_.intensity;
        cfg.baseVelocity.y *= 1.25f;
    } else {
        cfg.emitRate *= state_.intensity;
    }
    cfg.active = true;
    particles_.SetConfig(cfg);
}

}  // namespace frameflow::renderer
