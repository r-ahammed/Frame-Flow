#pragma once

#include "Core/Math.hpp"
#include "Renderer/Mesh.hpp"

#include <array>
#include <cstdint>
#include <vector>

namespace frameflow::procedural {

enum class BlockType : uint8_t {
    Air = 0,
    Grass,
    Dirt,
    Stone,
    Sand,
    Water,
    Wood,
    Leaves
};

/**
 * @brief Compact 16x32x16 voxel chunk with face-culled meshing and deterministic terrain generation.
 */
class VoxelChunk {
public:
    static constexpr int kSizeX = 16;
    static constexpr int kSizeY = 32;
    static constexpr int kSizeZ = 16;

    VoxelChunk() { blocks_.fill(BlockType::Air); }

    void SetBlock(int x, int y, int z, BlockType type);
    BlockType GetBlock(int x, int y, int z) const;
    bool IsSolid(int x, int y, int z) const;

    void Clear() { blocks_.fill(BlockType::Air); }
    void GenerateTerrain(int chunkX, int chunkZ, uint64_t seed);

    /**
     * @brief Emits only visible exterior faces (culling hidden internal voxel faces).
     */
    void BuildMeshData(std::vector<renderer::Vertex>& outVertices, std::vector<uint32_t>& outIndices) const;

    static math::Vec3 GetBlockColor(BlockType type);

private:
    static size_t Index(int x, int y, int z) {
        return static_cast<size_t>((y * kSizeZ + z) * kSizeX + x);
    }

    std::array<BlockType, static_cast<size_t>(kSizeX * kSizeY * kSizeZ)> blocks_{};
};

}  // namespace frameflow::procedural
