#include "Procedural/VoxelChunk.hpp"
#include "Procedural/Noise.hpp"

#include <algorithm>
#include <cmath>

namespace frameflow::procedural {

namespace {

struct FaceDef {
    int dx, dy, dz;
    math::Vec3 normal;
    std::array<math::Vec3, 4> corners;
};

constexpr std::array<FaceDef, 6> kFaces = {{
    // +X
    {1, 0, 0, {1.0f, 0.0f, 0.0f}, {{{1, 0, 1}, {1, 0, 0}, {1, 1, 0}, {1, 1, 1}}}},
    // -X
    {-1, 0, 0, {-1.0f, 0.0f, 0.0f}, {{{0, 0, 0}, {0, 0, 1}, {0, 1, 1}, {0, 1, 0}}}},
    // +Y
    {0, 1, 0, {0.0f, 1.0f, 0.0f}, {{{0, 1, 1}, {1, 1, 1}, {1, 1, 0}, {0, 1, 0}}}},
    // -Y
    {0, -1, 0, {0.0f, -1.0f, 0.0f}, {{{0, 0, 0}, {1, 0, 0}, {1, 0, 1}, {0, 0, 1}}}},
    // +Z
    {0, 0, 1, {0.0f, 0.0f, 1.0f}, {{{0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}}}},
    // -Z
    {0, 0, -1, {0.0f, 0.0f, -1.0f}, {{{1, 0, 0}, {0, 0, 0}, {0, 1, 0}, {1, 1, 0}}}}
}};

}  // namespace

void VoxelChunk::SetBlock(int x, int y, int z, BlockType type) {
    if (x < 0 || x >= kSizeX || y < 0 || y >= kSizeY || z < 0 || z >= kSizeZ) {
        return;
    }
    blocks_[Index(x, y, z)] = type;
}

BlockType VoxelChunk::GetBlock(int x, int y, int z) const {
    if (x < 0 || x >= kSizeX || y < 0 || y >= kSizeY || z < 0 || z >= kSizeZ) {
        return BlockType::Air;
    }
    return blocks_[Index(x, y, z)];
}

bool VoxelChunk::IsSolid(int x, int y, int z) const {
    return GetBlock(x, y, z) != BlockType::Air;
}

math::Vec3 VoxelChunk::GetBlockColor(BlockType type) {
    switch (type) {
        case BlockType::Grass:  return {0.30f, 0.72f, 0.28f};
        case BlockType::Dirt:   return {0.52f, 0.36f, 0.22f};
        case BlockType::Stone:  return {0.52f, 0.54f, 0.58f};
        case BlockType::Sand:   return {0.88f, 0.82f, 0.54f};
        case BlockType::Water:  return {0.20f, 0.52f, 0.88f};
        case BlockType::Wood:   return {0.46f, 0.30f, 0.16f};
        case BlockType::Leaves: return {0.22f, 0.58f, 0.22f};
        case BlockType::Air:    return {0.0f, 0.0f, 0.0f};
    }
    return {1.0f, 1.0f, 1.0f};
}

void VoxelChunk::GenerateTerrain(int chunkX, int chunkZ, uint64_t seed) {
    Clear();
    PerlinNoise noise(seed);

    constexpr int kWaterLevel = 8;
    for (int z = 0; z < kSizeZ; ++z) {
        for (int x = 0; x < kSizeX; ++x) {
            const float wx = static_cast<float>(chunkX * kSizeX + x) * 0.045f;
            const float wz = static_cast<float>(chunkZ * kSizeZ + z) * 0.045f;
            const float n = noise.Fbm2D(wx, wz, 4, 2.0f, 0.5f);
            const int height = std::clamp(static_cast<int>(std::round((n * 0.5f + 0.5f) * 18.0f)) + 3, 1, kSizeY - 2);

            for (int y = 0; y <= height; ++y) {
                BlockType type = BlockType::Stone;
                if (y == height) {
                    type = (height <= kWaterLevel + 1) ? BlockType::Sand : BlockType::Grass;
                } else if (y >= height - 3) {
                    type = (height <= kWaterLevel + 1) ? BlockType::Sand : BlockType::Dirt;
                }
                SetBlock(x, y, z, type);
            }

            if (height < kWaterLevel) {
                for (int y = height + 1; y <= kWaterLevel; ++y) {
                    SetBlock(x, y, z, BlockType::Water);
                }
            }
        }
    }
}

void VoxelChunk::BuildMeshData(std::vector<renderer::Vertex>& outVertices, std::vector<uint32_t>& outIndices) const {
    outVertices.clear();
    outIndices.clear();

    for (int y = 0; y < kSizeY; ++y) {
        for (int z = 0; z < kSizeZ; ++z) {
            for (int x = 0; x < kSizeX; ++x) {
                const BlockType block = GetBlock(x, y, z);
                if (block == BlockType::Air) {
                    continue;
                }

                const math::Vec3 color = GetBlockColor(block);
                const math::Vec3 basePos(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));

                for (const auto& face : kFaces) {
                    if (IsSolid(x + face.dx, y + face.dy, z + face.dz)) {
                        continue;  // Hidden internal face culled
                    }

                    const uint32_t baseIdx = static_cast<uint32_t>(outVertices.size());
                    outVertices.push_back({basePos + face.corners[0], face.normal, {0.0f, 0.0f}, color, {1, 0, 0}});
                    outVertices.push_back({basePos + face.corners[1], face.normal, {1.0f, 0.0f}, color, {1, 0, 0}});
                    outVertices.push_back({basePos + face.corners[2], face.normal, {1.0f, 1.0f}, color, {1, 0, 0}});
                    outVertices.push_back({basePos + face.corners[3], face.normal, {0.0f, 1.0f}, color, {1, 0, 0}});

                    outIndices.push_back(baseIdx + 0);
                    outIndices.push_back(baseIdx + 1);
                    outIndices.push_back(baseIdx + 2);
                    outIndices.push_back(baseIdx + 2);
                    outIndices.push_back(baseIdx + 3);
                    outIndices.push_back(baseIdx + 0);
                }
            }
        }
    }
}

}  // namespace frameflow::procedural
