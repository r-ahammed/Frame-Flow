#pragma once

#include "Core/Math.hpp"
#include "Procedural/VoxelChunk.hpp"
#include "Renderer/Mesh.hpp"

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

namespace frameflow::procedural {

struct ChunkCoord {
    int x = 0;
    int z = 0;

    bool operator==(const ChunkCoord& other) const noexcept {
        return x == other.x && z == other.z;
    }
};

struct ChunkCoordHash {
    size_t operator()(const ChunkCoord& coord) const noexcept {
        const uint64_t ux = static_cast<uint64_t>(static_cast<uint32_t>(coord.x));
        const uint64_t uz = static_cast<uint64_t>(static_cast<uint32_t>(coord.z));
        return static_cast<size_t>((ux * 73856093ULL) ^ (uz * 19349663ULL));
    }
};

struct ManagedChunk {
    ChunkCoord coord{};
    VoxelChunk chunk;
    std::vector<renderer::Vertex> vertices;
    std::vector<uint32_t> indices;
    bool dirty = true;
    uint64_t lastUsedTick = 0;
};

/**
 * @brief Streams, remeshes, and LRU-evicts VoxelChunks around a focus position within a memory budget.
 */
class VoxelChunkManager {
public:
    explicit VoxelChunkManager(uint64_t seed = 1337, size_t maxCachedChunks = 64) noexcept;

    /**
     * @brief Loads chunks within viewRadiusChunks of worldPos, remeshes dirty chunks, and evicts LRU entries.
     * @return Number of newly generated chunks during this update.
     */
    size_t UpdateFocus(const math::Vec3& worldPos, int viewRadiusChunks);

    void SetBlockWorld(int wx, int wy, int wz, BlockType type);
    BlockType GetBlockWorld(int wx, int wy, int wz) const;

    /**
     * @brief Rebuilds mesh buffers for all dirty chunks. Returns count of chunks rebuilt.
     */
    size_t RebuildDirtyChunks();

    const ManagedChunk* GetChunk(int cx, int cz) const;
    size_t LoadedChunkCount() const noexcept { return chunks_.size(); }
    size_t DirtyChunkCount() const noexcept;
    size_t EstimatedMemoryBytes() const noexcept;

    void SetMaxCachedChunks(size_t maxCachedChunks) noexcept { maxCachedChunks_ = maxCachedChunks; }
    size_t MaxCachedChunks() const noexcept { return maxCachedChunks_; }
    uint64_t Seed() const noexcept { return seed_; }

    void Clear() noexcept { chunks_.clear(); }

private:
    static ChunkCoord WorldToChunk(int wx, int wz) noexcept;
    static int FloorDiv(int value, int divisor) noexcept;
    static int PositiveMod(int value, int divisor) noexcept;
    void EvictToBudget(ChunkCoord focusChunk);

    uint64_t seed_ = 1337;
    size_t maxCachedChunks_ = 64;
    uint64_t tick_ = 0;
    std::unordered_map<ChunkCoord, ManagedChunk, ChunkCoordHash> chunks_;
};

}  // namespace frameflow::procedural
