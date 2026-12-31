#include "Procedural/VoxelChunkManager.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace frameflow::procedural {

VoxelChunkManager::VoxelChunkManager(uint64_t seed, size_t maxCachedChunks) noexcept
    : seed_(seed), maxCachedChunks_(maxCachedChunks) {}

int VoxelChunkManager::FloorDiv(int value, int divisor) noexcept {
    int q = value / divisor;
    int r = value % divisor;
    if (r != 0 && ((r < 0) != (divisor < 0))) {
        --q;
    }
    return q;
}

int VoxelChunkManager::PositiveMod(int value, int divisor) noexcept {
    int r = value % divisor;
    if (r < 0) {
        r += divisor;
    }
    return r;
}

ChunkCoord VoxelChunkManager::WorldToChunk(int wx, int wz) noexcept {
    return ChunkCoord{FloorDiv(wx, VoxelChunk::kSizeX), FloorDiv(wz, VoxelChunk::kSizeZ)};
}

size_t VoxelChunkManager::UpdateFocus(const math::Vec3& worldPos, int viewRadiusChunks) {
    ++tick_;
    const int clampedRadius = std::max(0, viewRadiusChunks);
    const ChunkCoord center{
        static_cast<int>(std::floor(worldPos.x / static_cast<float>(VoxelChunk::kSizeX))),
        static_cast<int>(std::floor(worldPos.z / static_cast<float>(VoxelChunk::kSizeZ)))
    };

    size_t created = 0;
    for (int dz = -clampedRadius; dz <= clampedRadius; ++dz) {
        for (int dx = -clampedRadius; dx <= clampedRadius; ++dx) {
            const ChunkCoord coord{center.x + dx, center.z + dz};
            auto it = chunks_.find(coord);
            if (it == chunks_.end()) {
                ManagedChunk entry;
                entry.coord = coord;
                entry.chunk.GenerateTerrain(coord.x, coord.z, seed_);
                entry.dirty = true;
                entry.lastUsedTick = tick_;
                it = chunks_.emplace(coord, std::move(entry)).first;
                ++created;
            } else {
                it->second.lastUsedTick = tick_;
            }
        }
    }

    EvictToBudget(center);
    RebuildDirtyChunks();
    return created;
}

void VoxelChunkManager::SetBlockWorld(int wx, int wy, int wz, BlockType type) {
    if (wy < 0 || wy >= VoxelChunk::kSizeY) {
        return;
    }
    const ChunkCoord coord = WorldToChunk(wx, wz);
    const int lx = PositiveMod(wx, VoxelChunk::kSizeX);
    const int lz = PositiveMod(wz, VoxelChunk::kSizeZ);

    auto it = chunks_.find(coord);
    if (it == chunks_.end()) {
        ManagedChunk entry;
        entry.coord = coord;
        entry.chunk.GenerateTerrain(coord.x, coord.z, seed_);
        entry.lastUsedTick = ++tick_;
        it = chunks_.emplace(coord, std::move(entry)).first;
    }

    it->second.chunk.SetBlock(lx, wy, lz, type);
    it->second.dirty = true;
    it->second.lastUsedTick = tick_;
}

BlockType VoxelChunkManager::GetBlockWorld(int wx, int wy, int wz) const {
    if (wy < 0 || wy >= VoxelChunk::kSizeY) {
        return BlockType::Air;
    }
    const ChunkCoord coord = WorldToChunk(wx, wz);
    const auto it = chunks_.find(coord);
    if (it == chunks_.end()) {
        return BlockType::Air;
    }
    const int lx = PositiveMod(wx, VoxelChunk::kSizeX);
    const int lz = PositiveMod(wz, VoxelChunk::kSizeZ);
    return it->second.chunk.GetBlock(lx, wy, lz);
}

size_t VoxelChunkManager::RebuildDirtyChunks() {
    size_t rebuilt = 0;
    for (auto& [coord, entry] : chunks_) {
        if (entry.dirty) {
            entry.chunk.BuildMeshData(entry.vertices, entry.indices);
            entry.dirty = false;
            ++rebuilt;
        }
    }
    return rebuilt;
}

const ManagedChunk* VoxelChunkManager::GetChunk(int cx, int cz) const {
    const auto it = chunks_.find(ChunkCoord{cx, cz});
    if (it == chunks_.end()) {
        return nullptr;
    }
    return &it->second;
}

size_t VoxelChunkManager::DirtyChunkCount() const noexcept {
    size_t count = 0;
    for (const auto& [coord, entry] : chunks_) {
        if (entry.dirty) {
            ++count;
        }
    }
    return count;
}

size_t VoxelChunkManager::EstimatedMemoryBytes() const noexcept {
    size_t bytes = 0;
    for (const auto& [coord, entry] : chunks_) {
        bytes += sizeof(ManagedChunk);
        bytes += entry.vertices.capacity() * sizeof(renderer::Vertex);
        bytes += entry.indices.capacity() * sizeof(uint32_t);
    }
    return bytes;
}

void VoxelChunkManager::EvictToBudget(ChunkCoord focusChunk) {
    if (chunks_.size() <= maxCachedChunks_) {
        return;
    }

    struct EvictCandidate {
        ChunkCoord coord;
        uint64_t lastUsedTick;
        int distSq;
    };

    std::vector<EvictCandidate> candidates;
    candidates.reserve(chunks_.size());
    for (const auto& [coord, entry] : chunks_) {
        const int dx = coord.x - focusChunk.x;
        const int dz = coord.z - focusChunk.z;
        candidates.push_back(EvictCandidate{coord, entry.lastUsedTick, dx * dx + dz * dz});
    }

    std::sort(candidates.begin(), candidates.end(), [](const EvictCandidate& a, const EvictCandidate& b) {
        if (a.lastUsedTick != b.lastUsedTick) {
            return a.lastUsedTick < b.lastUsedTick;
        }
        return a.distSq > b.distSq;
    });

    const size_t toEvict = chunks_.size() - maxCachedChunks_;
    for (size_t i = 0; i < toEvict && i < candidates.size(); ++i) {
        chunks_.erase(candidates[i].coord);
    }
}

}  // namespace frameflow::procedural
