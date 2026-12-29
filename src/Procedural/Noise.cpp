#include "Procedural/Noise.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace frameflow::procedural {

namespace {

float Fade(float t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float Lerp(float a, float b, float t) {
    return a + t * (b - a);
}

float Grad2(uint8_t hash, float x, float y) {
    switch (hash & 7u) {
        case 0: return  x + y;
        case 1: return -x + y;
        case 2: return  x - y;
        case 3: return -x - y;
        case 4: return  x;
        case 5: return -x;
        case 6: return  y;
        default: return -y;
    }
}

float Grad3(uint8_t hash, float x, float y, float z) {
    const uint8_t h = hash & 15u;
    const float u = (h < 8u) ? x : y;
    const float v = (h < 4u) ? y : ((h == 12u || h == 14u) ? x : z);
    return ((h & 1u) == 0u ? u : -u) + ((h & 2u) == 0u ? v : -v);
}

}  // namespace

uint64_t SeededRng::NextU64() {
    uint64_t z = (state_ += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

float SeededRng::NextFloat() {
    return static_cast<float>((NextU64() >> 40) & 0xFFFFFFULL) / static_cast<float>(0x1000000ULL);
}

float SeededRng::NextRange(float minVal, float maxVal) {
    return minVal + (maxVal - minVal) * NextFloat();
}

int SeededRng::NextInt(int minInclusive, int maxInclusive) {
    if (maxInclusive <= minInclusive) {
        return minInclusive;
    }
    const uint64_t span = static_cast<uint64_t>(maxInclusive - minInclusive) + 1ULL;
    return minInclusive + static_cast<int>(NextU64() % span);
}

PerlinNoise::PerlinNoise(uint64_t seed) {
    Reseed(seed);
}

void PerlinNoise::Reseed(uint64_t seed) {
    std::array<uint8_t, 256> p{};
    std::iota(p.begin(), p.end(), static_cast<uint8_t>(0));

    SeededRng rng(seed);
    for (int i = 255; i > 0; --i) {
        const int j = rng.NextInt(0, i);
        std::swap(p[static_cast<size_t>(i)], p[static_cast<size_t>(j)]);
    }

    for (size_t i = 0; i < 256; ++i) {
        perm_[i] = p[i];
        perm_[i + 256] = p[i];
    }
}

float PerlinNoise::Noise2D(float x, float y) const {
    const int xi = static_cast<int>(std::floor(x)) & 255;
    const int yi = static_cast<int>(std::floor(y)) & 255;
    const float xf = x - std::floor(x);
    const float yf = y - std::floor(y);

    const float u = Fade(xf);
    const float v = Fade(yf);

    const uint8_t aa = perm_[static_cast<size_t>(perm_[static_cast<size_t>(xi)] + yi)];
    const uint8_t ab = perm_[static_cast<size_t>(perm_[static_cast<size_t>(xi)] + yi + 1)];
    const uint8_t ba = perm_[static_cast<size_t>(perm_[static_cast<size_t>(xi + 1)] + yi)];
    const uint8_t bb = perm_[static_cast<size_t>(perm_[static_cast<size_t>(xi + 1)] + yi + 1)];

    const float x1 = Lerp(Grad2(aa, xf, yf), Grad2(ba, xf - 1.0f, yf), u);
    const float x2 = Lerp(Grad2(ab, xf, yf - 1.0f), Grad2(bb, xf - 1.0f, yf - 1.0f), u);
    return Lerp(x1, x2, v);
}

float PerlinNoise::Noise3D(float x, float y, float z) const {
    const int xi = static_cast<int>(std::floor(x)) & 255;
    const int yi = static_cast<int>(std::floor(y)) & 255;
    const int zi = static_cast<int>(std::floor(z)) & 255;
    const float xf = x - std::floor(x);
    const float yf = y - std::floor(y);
    const float zf = z - std::floor(z);

    const float u = Fade(xf);
    const float v = Fade(yf);
    const float w = Fade(zf);

    const int A = perm_[static_cast<size_t>(xi)] + yi;
    const int AA = perm_[static_cast<size_t>(A)] + zi;
    const int AB = perm_[static_cast<size_t>(A + 1)] + zi;
    const int B = perm_[static_cast<size_t>(xi + 1)] + yi;
    const int BA = perm_[static_cast<size_t>(B)] + zi;
    const int BB = perm_[static_cast<size_t>(B + 1)] + zi;

    const float x1 = Lerp(
        Grad3(perm_[static_cast<size_t>(AA)], xf, yf, zf),
        Grad3(perm_[static_cast<size_t>(BA)], xf - 1.0f, yf, zf),
        u
    );
    const float x2 = Lerp(
        Grad3(perm_[static_cast<size_t>(AB)], xf, yf - 1.0f, zf),
        Grad3(perm_[static_cast<size_t>(BB)], xf - 1.0f, yf - 1.0f, zf),
        u
    );
    const float y1 = Lerp(x1, x2, v);

    const float x3 = Lerp(
        Grad3(perm_[static_cast<size_t>(AA + 1)], xf, yf, zf - 1.0f),
        Grad3(perm_[static_cast<size_t>(BA + 1)], xf - 1.0f, yf, zf - 1.0f),
        u
    );
    const float x4 = Lerp(
        Grad3(perm_[static_cast<size_t>(AB + 1)], xf, yf - 1.0f, zf - 1.0f),
        Grad3(perm_[static_cast<size_t>(BB + 1)], xf - 1.0f, yf - 1.0f, zf - 1.0f),
        u
    );
    const float y2 = Lerp(x3, x4, v);

    return Lerp(y1, y2, w);
}

float PerlinNoise::Fbm2D(float x, float y, int octaves, float lacunarity, float gain) const {
    float sum = 0.0f;
    float amp = 1.0f;
    float freq = 1.0f;
    float maxAmp = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += Noise2D(x * freq, y * freq) * amp;
        maxAmp += amp;
        freq *= lacunarity;
        amp *= gain;
    }
    return (maxAmp > 0.0f) ? (sum / maxAmp) : 0.0f;
}

float PerlinNoise::Fbm3D(float x, float y, float z, int octaves, float lacunarity, float gain) const {
    float sum = 0.0f;
    float amp = 1.0f;
    float freq = 1.0f;
    float maxAmp = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += Noise3D(x * freq, y * freq, z * freq) * amp;
        maxAmp += amp;
        freq *= lacunarity;
        amp *= gain;
    }
    return (maxAmp > 0.0f) ? (sum / maxAmp) : 0.0f;
}

}  // namespace frameflow::procedural
