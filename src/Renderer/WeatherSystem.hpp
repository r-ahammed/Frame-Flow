#pragma once

#include "Core/Math.hpp"
#include "Renderer/ParticleSystem.hpp"
#include "Renderer/Renderer.hpp"

#include <cstdint>

namespace frameflow::renderer {

enum class WeatherType {
    Clear = 0,
    Rain,
    Storm,
    Snow,
    Ash
};

struct WeatherState {
    WeatherType type = WeatherType::Clear;
    float intensity = 1.0f;
    math::Vec3 windVelocity{0.8f, 0.0f, 0.2f};
    float lightningFlash = 0.0f;
    float wetness = 0.0f;
};

/**
 * @brief Dynamic weather controller driving GPU particles, wind drift,
 *        lightning flashes, fog density, and surface wetness modulation.
 */
class WeatherSystem {
public:
    explicit WeatherSystem(std::size_t maxParticles = 2048);

    void SetWeather(WeatherType type, float intensity = 1.0f);
    void SetWindVelocity(const math::Vec3& wind) noexcept { state_.windVelocity = wind; }

    void Update(float deltaSeconds, const math::Vec3& focusCenter = {0.0f, 0.0f, 0.0f});

    void ApplyToEnvironment(
        RenderEnvironmentSettings& env,
        float& outSunScale,
        float& outLightningAmbientBoost
    ) const;

    bool CreateGpuResources() { return particles_.CreateGpuResources(); }
    void DestroyGpuResources() { particles_.DestroyGpuResources(); }
    void Draw(const math::Mat4& viewProjection) { particles_.Draw(viewProjection); }

    const WeatherState& GetState() const noexcept { return state_; }
    std::size_t GetActiveParticleCount() const noexcept { return particles_.GetActiveCount(); }

private:
    void SyncEmitterConfig(const math::Vec3& focusCenter);

    WeatherState state_{};
    ParticleSystem particles_;
    float stormClock_ = 0.0f;
    float nextLightningTime_ = 3.5f;
};

}  // namespace frameflow::renderer
