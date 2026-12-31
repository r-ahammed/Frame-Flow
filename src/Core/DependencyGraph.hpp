#pragma once

#include <cstdint>
#include <limits>
#include <unordered_map>
#include <vector>

namespace frameflow::core {

enum class DependencyDomain {
    VisualObject = 0,
    Camera,
    Lighting,
    AudioTrack
};

struct FrameRange {
    int startFrame = 0;
    int endFrame = 0;
};

/**
 * @brief Tracks per-domain dependency hashes so visual frame caches survive
 *        audio-only edits and object/camera changes invalidate only affected
 *        frame ranges (Selective Regeneration, Project 129).
 */
class DependencyGraph {
public:
    void SetNodeRange(
        DependencyDomain domain,
        std::uint64_t nodeId,
        std::uint64_t versionHash,
        int startFrame = 0,
        int endFrame = std::numeric_limits<int>::max()
    );

    void MarkChanged(DependencyDomain domain, std::uint64_t nodeId, std::uint64_t newVersionHash);

    std::uint64_t ComputeVisualFrameHash(int frameIndex) const;
    std::uint64_t ComputeAudioMixHash() const;

    std::vector<FrameRange> ConsumeDirtyVisualRanges();
    bool ConsumeAudioDirty() noexcept;
    bool IsAudioDirty() const noexcept { return audioDirty_; }

    void Clear();

private:
    struct NodeEntry {
        DependencyDomain domain = DependencyDomain::VisualObject;
        std::uint64_t nodeId = 0;
        std::uint64_t versionHash = 0;
        int startFrame = 0;
        int endFrame = std::numeric_limits<int>::max();
    };

    static std::uint64_t MakeKey(DependencyDomain domain, std::uint64_t nodeId) noexcept;

    std::unordered_map<std::uint64_t, NodeEntry> nodes_;
    std::vector<FrameRange> dirtyVisualRanges_;
    bool audioDirty_ = false;
};

}  // namespace frameflow::core
