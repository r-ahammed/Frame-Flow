#pragma once

#include <cstdint>
#include <list>
#include <unordered_map>
#include <vector>

namespace frameflow::video {

struct CachedFrame {
    int width = 0;
    int height = 0;
    std::uint64_t dependencyHash = 0;
    std::vector<std::uint8_t> rgbaBytes;
};

/**
 * @brief Memory-bounded LRU frame cache with dependency-hash invalidation.
 *
 * Enables selective regeneration (audio-only edits reuse cached visual frames)
 * while staying within a strict RAM budget.
 */
class FrameCache {
public:
    explicit FrameCache(std::size_t maxMemoryBytes = 256ull * 1024ull * 1024ull);

    void Put(int frameIndex, int width, int height, std::uint64_t dependencyHash, std::vector<std::uint8_t> rgbaBytes);
    const CachedFrame* Get(int frameIndex, std::uint64_t expectedHash);

    void InvalidateFrame(int frameIndex);
    void InvalidateRange(int startFrameInclusive, int endFrameInclusive);
    void Clear();

    std::size_t GetUsedBytes() const noexcept { return usedBytes_; }
    std::size_t GetMaxBytes() const noexcept { return maxMemoryBytes_; }
    std::size_t GetEntryCount() const noexcept { return entries_.size(); }

private:
    struct CacheEntry {
        CachedFrame frame;
        std::list<int>::iterator lruIt;
    };

    void EvictIfNeeded(std::size_t incomingBytes);

    std::size_t maxMemoryBytes_;
    std::size_t usedBytes_ = 0;
    std::list<int> lruOrder_;
    std::unordered_map<int, CacheEntry> entries_;
};

}  // namespace frameflow::video
