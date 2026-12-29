#pragma once

#include <array>
#include <cstdint>

namespace frameflow::procedural {

/**
 * @brief Deterministic seeded PRNG (SplitMix64) for reproducible procedural generation.
 */
class SeededRng {
public:
    explicit SeededRng(uint64_t seed = 1337) : state_(seed) {}

    void SetSeed(uint64_t seed) { state_ = seed; }
    uint64_t NextU64();
    float NextFloat();                      // [0.0f, 1.0f)
    float NextRange(float minVal, float maxVal);
    int NextInt(int minInclusive, int maxInclusive);

private:
    uint64_t state_ = 1337;
};

/**
 * @brief Deterministic seeded 2D/3D Perlin noise and Fractional Brownian Motion (FBM).
 */
class PerlinNoise {
public:
    explicit PerlinNoise(uint64_t seed = 1337);

    void Reseed(uint64_t seed);
    float Noise2D(float x, float y) const;
    float Noise3D(float x, float y, float z) const;

    float Fbm2D(float x, float y, int octaves = 4, float lacunarity = 2.0f, float gain = 0.5f) const;
    float Fbm3D(float x, float y, float z, int octaves = 4, float lacunarity = 2.0f, float gain = 0.5f) const;

private:
    std::array<uint8_t, 512> perm_{};
};

}  // namespace frameflow::procedural
