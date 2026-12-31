#include "Core/DependencyGraph.hpp"

namespace frameflow::core {

namespace {
std::uint64_t MixHash(std::uint64_t seed, std::uint64_t value) noexcept {
    seed ^= value + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
    return seed;
}
}  // namespace

std::uint64_t DependencyGraph::MakeKey(DependencyDomain domain, std::uint64_t nodeId) noexcept {
    return (static_cast<std::uint64_t>(domain) << 56) ^ nodeId;
}

void DependencyGraph::SetNodeRange(
    DependencyDomain domain,
    std::uint64_t nodeId,
    std::uint64_t versionHash,
    int startFrame,
    int endFrame
) {
    const std::uint64_t key = MakeKey(domain, nodeId);
    auto it = nodes_.find(key);
    const bool changed = (it == nodes_.end()) || (it->second.versionHash != versionHash);

    nodes_[key] = NodeEntry{domain, nodeId, versionHash, startFrame, endFrame};

    if (changed) {
        if (domain == DependencyDomain::AudioTrack) {
            audioDirty_ = true;
        } else {
            dirtyVisualRanges_.push_back({startFrame, endFrame});
        }
    }
}

void DependencyGraph::MarkChanged(DependencyDomain domain, std::uint64_t nodeId, std::uint64_t newVersionHash) {
    const std::uint64_t key = MakeKey(domain, nodeId);
    auto it = nodes_.find(key);
    if (it == nodes_.end()) {
        SetNodeRange(domain, nodeId, newVersionHash);
        return;
    }

    if (it->second.versionHash != newVersionHash) {
        it->second.versionHash = newVersionHash;
        if (domain == DependencyDomain::AudioTrack) {
            audioDirty_ = true;
        } else {
            dirtyVisualRanges_.push_back({it->second.startFrame, it->second.endFrame});
        }
    }
}

std::uint64_t DependencyGraph::ComputeVisualFrameHash(int frameIndex) const {
    std::uint64_t h = 0xcbf29ce484222325ull;
    for (const auto& [key, entry] : nodes_) {
        if (entry.domain == DependencyDomain::AudioTrack) {
            continue;
        }
        if (frameIndex >= entry.startFrame && frameIndex <= entry.endFrame) {
            h = MixHash(h, key);
            h = MixHash(h, entry.versionHash);
        }
    }
    return h;
}

std::uint64_t DependencyGraph::ComputeAudioMixHash() const {
    std::uint64_t h = 0x84222325cbf29ce4ull;
    for (const auto& [key, entry] : nodes_) {
        if (entry.domain != DependencyDomain::AudioTrack) {
            continue;
        }
        h = MixHash(h, key);
        h = MixHash(h, entry.versionHash);
    }
    return h;
}

std::vector<FrameRange> DependencyGraph::ConsumeDirtyVisualRanges() {
    std::vector<FrameRange> out;
    out.swap(dirtyVisualRanges_);
    return out;
}

bool DependencyGraph::ConsumeAudioDirty() noexcept {
    const bool wasDirty = audioDirty_;
    audioDirty_ = false;
    return wasDirty;
}

void DependencyGraph::Clear() {
    nodes_.clear();
    dirtyVisualRanges_.clear();
    audioDirty_ = false;
}

}  // namespace frameflow::core
