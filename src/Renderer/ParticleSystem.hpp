#pragma once

#include "Core/Math.hpp"
#include "Renderer/Shader.hpp"

#include <cstdint>
#include <vector>

namespace frameflow::renderer {

enum class ParticlePreset {
    Sparks,
    Smoke,
    Rain,
    Snow,
    Ash
};

struct ParticleEmitterConfig {
    math::Vec3 origin{0.0f, 0.0f, 0.0f};
    math::Vec3 baseVelocity{0.0f, 3.0f, 0.0f};
    math::Vec3 gravity{0.0f, -9.81f, 0.0f};
    math::Vec3 spawnExtents{0.25f, 0.0f, 0.25f};
    math::Vec4 startColor{1.0f, 0.75f, 0.25f, 1.0f};
    math::Vec4 endColor{1.0f, 0.2f, 0.05f, 0.0f};
    float startSize = 10.0f;
    float endSize = 2.0f;
    float minLifetime = 0.6f;
    float maxLifetime = 1.6f;
    float velocityRandomness = 1.0f;
    float emitRate = 60.0f;  // particles per second
    bool active = true;

    static ParticleEmitterConfig FromPreset(ParticlePreset preset);
};

struct Particle {
    math::Vec3 position{0.0f};
    math::Vec3 velocity{0.0f};
    math::Vec4 color{1.0f};
    float size = 8.0f;
    float age = 0.0f;
    float lifetime = 1.0f;
    bool alive = false;
};

/**
 * @brief Preallocated particle pool and RAII OpenGL point-sprite renderer.
 *
 * Avoids per-frame heap allocations to stay friendly to 4 GB VRAM / 16 GB RAM
 * hardware budgets.
 */
class ParticleSystem {
public:
    explicit ParticleSystem(std::size_t maxParticles = 2048);
    ~ParticleSystem();

    ParticleSystem(const ParticleSystem&) = delete;
    ParticleSystem& operator=(const ParticleSystem&) = delete;
    ParticleSystem(ParticleSystem&&) = delete;
    ParticleSystem& operator=(ParticleSystem&&) = delete;

    void SetConfig(const ParticleEmitterConfig& config) noexcept { config_ = config; }
    const ParticleEmitterConfig& GetConfig() const noexcept { return config_; }

    void EmitBurst(std::size_t count);
    void Update(float deltaSeconds);
    void Clear();

    std::size_t GetActiveCount() const noexcept { return activeCount_; }
    std::size_t GetCapacity() const noexcept { return pool_.size(); }
    const std::vector<Particle>& GetPool() const noexcept { return pool_; }

    bool CreateGpuResources();
    void DestroyGpuResources();
    void Draw(const math::Mat4& viewProjection);

private:
    struct GpuParticleVertex {
        float x, y, z;
        float r, g, b, a;
        float size;
    };

    void SpawnOne();
    float NextRandom01();

    ParticleEmitterConfig config_{};
    std::vector<Particle> pool_;
    std::vector<GpuParticleVertex> gpuScratch_;
    std::size_t nextCursor_ = 0;
    std::size_t activeCount_ = 0;
    float emitAccumulator_ = 0.0f;
    std::uint32_t rngState_ = 0x9E3779B9u;

    unsigned int vao_ = 0;
    unsigned int vbo_ = 0;
    Shader shader_;
    bool gpuReady_ = false;
};

}  // namespace frameflow::renderer
