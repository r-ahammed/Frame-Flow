#include "Video/FrameCache.hpp"

#include <algorithm>

namespace frameflow::video {

FrameCache::FrameCache(std::size_t maxMemoryBytes)
    : maxMemoryBytes_(std::max<std::size_t>(1024, maxMemoryBytes)) {}

void FrameCache::Put(
    int frameIndex,
    int width,
    int height,
    std::uint64_t dependencyHash,
    std::vector<std::uint8_t> rgbaBytes
) {
    const std::size_t incomingBytes = rgbaBytes.size();
    if (incomingBytes > maxMemoryBytes_) {
        return;
    }

    InvalidateFrame(frameIndex);
    EvictIfNeeded(incomingBytes);

    lruOrder_.push_front(frameIndex);
    CacheEntry entry;
    entry.frame.width = width;
    entry.frame.height = height;
    entry.frame.dependencyHash = dependencyHash;
    entry.frame.rgbaBytes = std::move(rgbaBytes);
    entry.lruIt = lruOrder_.begin();

    usedBytes_ += incomingBytes;
    entries_.emplace(frameIndex, std::move(entry));
}

const CachedFrame* FrameCache::Get(int frameIndex, std::uint64_t expectedHash) {
    auto it = entries_.find(frameIndex);
    if (it == entries_.end()) {
        return nullptr;
    }
    if (it->second.frame.dependencyHash != expectedHash) {
        InvalidateFrame(frameIndex);
        return nullptr;
    }

    lruOrder_.splice(lruOrder_.begin(), lruOrder_, it->second.lruIt);
    return &it->second.frame;
}

void FrameCache::InvalidateFrame(int frameIndex) {
    auto it = entries_.find(frameIndex);
    if (it == entries_.end()) {
        return;
    }
    usedBytes_ -= it->second.frame.rgbaBytes.size();
    lruOrder_.erase(it->second.lruIt);
    entries_.erase(it);
}

void FrameCache::InvalidateRange(int startFrameInclusive, int endFrameInclusive) {
    for (int f = startFrameInclusive; f <= endFrameInclusive; ++f) {
        InvalidateFrame(f);
    }
}

void FrameCache::Clear() {
    entries_.clear();
    lruOrder_.clear();
    usedBytes_ = 0;
}

void FrameCache::EvictIfNeeded(std::size_t incomingBytes) {
    while (!lruOrder_.empty() && (usedBytes_ + incomingBytes > maxMemoryBytes_)) {
        const int oldestFrame = lruOrder_.back();
        InvalidateFrame(oldestFrame);
    }
}

}  // namespace frameflow::video
