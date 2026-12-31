#include "Core/DependencyGraph.hpp"
#include "Video/FrameCache.hpp"

#include <cassert>
#include <iostream>

int main() {
    using namespace frameflow::core;
    using namespace frameflow::video;

    DependencyGraph graph;
    graph.SetNodeRange(DependencyDomain::VisualObject, 1, 100ull, 0, 120);
    graph.SetNodeRange(DependencyDomain::Camera, 1, 200ull, 0, 240);
    graph.SetNodeRange(DependencyDomain::AudioTrack, 10, 300ull, 0, 240);
    (void)graph.ConsumeDirtyVisualRanges();
    (void)graph.ConsumeAudioDirty();

    FrameCache cache(1024 * 1024);
    const std::uint64_t f10HashBefore = graph.ComputeVisualFrameHash(10);
    const std::uint64_t f180HashBefore = graph.ComputeVisualFrameHash(180);
    cache.Put(10, 4, 4, f10HashBefore, std::vector<std::uint8_t>(64, 1));
    cache.Put(180, 4, 4, f180HashBefore, std::vector<std::uint8_t>(64, 2));

    // 1. Audio-only edit must NOT invalidate visual frame hashes!
    graph.MarkChanged(DependencyDomain::AudioTrack, 10, 301ull);
    assert(graph.IsAudioDirty());
    assert(graph.ConsumeDirtyVisualRanges().empty());
    assert(cache.Get(10, graph.ComputeVisualFrameHash(10)) != nullptr);
    assert(cache.Get(180, graph.ComputeVisualFrameHash(180)) != nullptr);

    // 2. Object edit in [0, 120] invalidates frame 10, keeps frame 180 cached!
    graph.MarkChanged(DependencyDomain::VisualObject, 1, 101ull);
    const auto dirty = graph.ConsumeDirtyVisualRanges();
    assert(dirty.size() == 1 && dirty[0].startFrame == 0 && dirty[0].endFrame == 120);
    assert(cache.Get(10, graph.ComputeVisualFrameHash(10)) == nullptr);
    assert(cache.Get(180, graph.ComputeVisualFrameHash(180)) != nullptr);

    std::cout << "[PASS] DependencyGraphTests passed." << std::endl;
    return 0;
}
