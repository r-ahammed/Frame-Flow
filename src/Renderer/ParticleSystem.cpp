#include "Renderer/ParticleSystem.hpp"

#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cstring>

namespace frameflow::renderer {

namespace {

constexpr const char* kParticleVertexShader = R"(
#version 450 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor;
layout (location = 2) in float aSize;

uniform mat4 uViewProjection;

out vec4 vColor;

void main() {
    vColor = aColor;
    gl_Position = uViewProjection * vec4(aPosition, 1.0);
    gl_PointSize = aSize;
}
)";

constexpr const char* kParticleFragmentShader = R"(
#version 450 core
in vec4 vColor;
out vec4 FragColor;

void main() {
    vec2 coord = gl_PointCoord * 2.0 - 1.0;
    float distSq = dot(coord, coord);
    if (distSq > 1.0) {
        discard;
    }
    float soft = 1.0 - distSq;
    FragColor = vec4(vColor.rgb, vColor.a * soft);
}
)";

}  // namespace

ParticleEmitterConfig ParticleEmitterConfig::FromPreset(ParticlePreset preset) {
    ParticleEmitterConfig cfg;
    switch (preset) {
        case ParticlePreset::Sparks:
            cfg.baseVelocity = {0.0f, 4.5f, 0.0f};
            cfg.gravity = {0.0f, -9.81f, 0.0f};
            cfg.spawnExtents = {0.15f, 0.05f, 0.15f};
            cfg.startColor = {1.0f, 0.85f, 0.35f, 1.0f};
            cfg.endColor = {1.0f, 0.25f, 0.05f, 0.0f};
            cfg.startSize = 9.0f;
            cfg.endSize = 2.0f;
            cfg.minLifetime = 0.4f;
            cfg.maxLifetime = 1.1f;
            cfg.velocityRandomness = 2.2f;
            cfg.emitRate = 90.0f;
            break;
        case ParticlePreset::Smoke:
            cfg.baseVelocity = {0.0f, 1.5f, 0.0f};
            cfg.gravity = {0.0f, 0.35f, 0.0f};
            cfg.spawnExtents = {0.35f, 0.1f, 0.35f};
            cfg.startColor = {0.45f, 0.45f, 0.48f, 0.65f};
            cfg.endColor = {0.25f, 0.25f, 0.28f, 0.0f};
            cfg.startSize = 14.0f;
            cfg.endSize = 28.0f;
            cfg.minLifetime = 1.5f;
            cfg.maxLifetime = 3.2f;
            cfg.velocityRandomness = 0.55f;
            cfg.emitRate = 30.0f;
            break;
        case ParticlePreset::Rain:
            cfg.origin = {0.0f, 10.0f, 0.0f};
            cfg.baseVelocity = {0.4f, -14.0f, 0.0f};
            cfg.gravity = {0.0f, -4.0f, 0.0f};
            cfg.spawnExtents = {10.0f, 0.5f, 10.0f};
            cfg.startColor = {0.65f, 0.78f, 0.95f, 0.75f};
            cfg.endColor = {0.65f, 0.78f, 0.95f, 0.15f};
            cfg.startSize = 5.0f;
            cfg.endSize = 4.0f;
            cfg.minLifetime = 0.8f;
            cfg.maxLifetime = 1.3f;
            cfg.velocityRandomness = 0.4f;
            cfg.emitRate = 240.0f;
            break;
        case ParticlePreset::Snow:
            cfg.origin = {0.0f, 9.0f, 0.0f};
            cfg.baseVelocity = {0.2f, -1.6f, 0.1f};
            cfg.gravity = {0.0f, -0.25f, 0.0f};
            cfg.spawnExtents = {10.0f, 0.5f, 10.0f};
            cfg.startColor = {0.95f, 0.97f, 1.0f, 0.9f};
            cfg.endColor = {0.95f, 0.97f, 1.0f, 0.0f};
            cfg.startSize = 8.0f;
            cfg.endSize = 6.0f;
            cfg.minLifetime = 3.0f;
            cfg.maxLifetime = 5.5f;
            cfg.velocityRandomness = 0.7f;
            cfg.emitRate = 120.0f;
            break;
        case ParticlePreset::Ash:
            cfg.origin = {0.0f, 6.0f, 0.0f};
            cfg.baseVelocity = {0.5f, -0.7f, 0.25f};
            cfg.gravity = {0.0f, -0.15f, 0.0f};
            cfg.spawnExtents = {8.0f, 1.0f, 8.0f};
            cfg.startColor = {0.55f, 0.52f, 0.5f, 0.7f};
            cfg.endColor = {0.2f, 0.2f, 0.2f, 0.0f};
            cfg.startSize = 7.0f;
            cfg.endSize = 4.0f;
            cfg.minLifetime = 2.5f;
            cfg.maxLifetime = 4.5f;
            cfg.velocityRandomness = 0.8f;
            cfg.emitRate = 75.0f;
            break;
    }
    return cfg;
}

ParticleSystem::ParticleSystem(std::size_t maxParticles)
    : pool_(std::max<std::size_t>(1, maxParticles)) {
    gpuScratch_.reserve(pool_.size());
}

ParticleSystem::~ParticleSystem() {
    DestroyGpuResources();
}

void ParticleSystem::Clear() {
    for (auto& p : pool_) {
        p.alive = false;
    }
    activeCount_ = 0;
    emitAccumulator_ = 0.0f;
}

void ParticleSystem::EmitBurst(std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        SpawnOne();
    }
}

void ParticleSystem::Update(float deltaSeconds) {
    if (deltaSeconds <= 0.0f) {
        return;
    }

    if (config_.active && config_.emitRate > 0.0f) {
        emitAccumulator_ += config_.emitRate * deltaSeconds;
        const std::size_t toSpawn = static_cast<std::size_t>(emitAccumulator_);
        emitAccumulator_ -= static_cast<float>(toSpawn);
        const std::size_t cappedSpawn = std::min(toSpawn, pool_.size());
        for (std::size_t i = 0; i < cappedSpawn; ++i) {
            SpawnOne();
        }
    }

    activeCount_ = 0;
    for (auto& p : pool_) {
        if (!p.alive) {
            continue;
        }
        p.age += deltaSeconds;
        if (p.age >= p.lifetime) {
            p.alive = false;
            continue;
        }

        const float t = std::clamp(p.age / std::max(0.0001f, p.lifetime), 0.0f, 1.0f);
        p.velocity += config_.gravity * deltaSeconds;
        p.position += p.velocity * deltaSeconds;
        p.color = glm::mix(config_.startColor, config_.endColor, t);
        p.size = glm::mix(config_.startSize, config_.endSize, t);
        ++activeCount_;
    }
}

bool ParticleSystem::CreateGpuResources() {
    if (gpuReady_) {
        return true;
    }

    if (!shader_.CompileFromSource(kParticleVertexShader, kParticleFragmentShader)) {
        return false;
    }

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(pool_.size() * sizeof(GpuParticleVertex)),
                 nullptr,
                 GL_STREAM_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GpuParticleVertex),
                          reinterpret_cast<void*>(offsetof(GpuParticleVertex, x)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(GpuParticleVertex),
                          reinterpret_cast<void*>(offsetof(GpuParticleVertex, r)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(GpuParticleVertex),
                          reinterpret_cast<void*>(offsetof(GpuParticleVertex, size)));

    glBindVertexArray(0);
    gpuReady_ = true;
    return true;
}

void ParticleSystem::DestroyGpuResources() {
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    shader_.Shutdown();
    gpuReady_ = false;
}

void ParticleSystem::Draw(const math::Mat4& viewProjection) {
    if (!gpuReady_ || activeCount_ == 0) {
        return;
    }

    gpuScratch_.clear();
    for (const auto& p : pool_) {
        if (!p.alive) {
            continue;
        }
        gpuScratch_.push_back({
            p.position.x, p.position.y, p.position.z,
            p.color.r, p.color.g, p.color.b, p.color.a,
            p.size
        });
    }

    if (gpuScratch_.empty()) {
        return;
    }

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    shader_.Bind();
    shader_.SetMat4("uViewProjection", glm::value_ptr(viewProjection));

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferSubData(GL_ARRAY_BUFFER,
                    0,
                    static_cast<GLsizeiptr>(gpuScratch_.size() * sizeof(GpuParticleVertex)),
                    gpuScratch_.data());
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(gpuScratch_.size()));
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void ParticleSystem::SpawnOne() {
    Particle& p = pool_[nextCursor_];
    nextCursor_ = (nextCursor_ + 1) % pool_.size();

    const float rx = (NextRandom01() * 2.0f - 1.0f);
    const float ry = (NextRandom01() * 2.0f - 1.0f);
    const float rz = (NextRandom01() * 2.0f - 1.0f);

    p.position = config_.origin + math::Vec3{
        rx * config_.spawnExtents.x,
        ry * config_.spawnExtents.y,
        rz * config_.spawnExtents.z
    };

    const float vx = (NextRandom01() * 2.0f - 1.0f) * config_.velocityRandomness;
    const float vy = (NextRandom01() * 2.0f - 1.0f) * config_.velocityRandomness;
    const float vz = (NextRandom01() * 2.0f - 1.0f) * config_.velocityRandomness;
    p.velocity = config_.baseVelocity + math::Vec3{vx, vy, vz};

    const float lifeT = NextRandom01();
    p.lifetime = glm::mix(std::max(0.05f, config_.minLifetime),
                          std::max(config_.minLifetime, config_.maxLifetime),
                          lifeT);
    p.age = 0.0f;
    p.color = config_.startColor;
    p.size = config_.startSize;
    p.alive = true;
}

float ParticleSystem::NextRandom01() {
    rngState_ ^= rngState_ << 13;
    rngState_ ^= rngState_ >> 17;
    rngState_ ^= rngState_ << 5;
    return static_cast<float>(rngState_ & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
}

}  // namespace frameflow::renderer
