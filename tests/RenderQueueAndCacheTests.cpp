#include "Video/FrameCache.hpp"
#include "Video/RenderQueue.hpp"

#include <cassert>
#include <iostream>

int main() {
    // 1. RenderQueue lifecycle
    {
        frameflow::video::RenderQueue queue;
        frameflow::video::RenderJob job1;
        job1.projectName = "SceneA";
        job1.outputPath = "a.mp4";
        frameflow::video::RenderJob job2;
        job2.projectName = "SceneB";
        job2.outputPath = "b.mp4";
        const std::string j1 = queue.Enqueue(std::move(job1));
        const std::string j2 = queue.Enqueue(std::move(job2));

        assert(queue.FindNextPendingIndex() == 0);
        assert(queue.MarkRunning(j1));
        assert(queue.UpdateProgress(j1, 0.5f));
        assert(queue.MarkCompleted(j1));
        assert(queue.FindNextPendingIndex() == 1);
        assert(queue.Cancel(j2));
        assert(!queue.FindNextPendingIndex().has_value());

        queue.ClearFinished();
        assert(queue.GetJobs().empty());
    }

    // 2. FrameCache LRU eviction & selective dependency-hash invalidation
    {
        frameflow::video::FrameCache cache(1024);
        cache.Put(0, 16, 16, 1001ull, std::vector<std::uint8_t>(512, 1));
        cache.Put(1, 16, 16, 1002ull, std::vector<std::uint8_t>(512, 2));
        assert(cache.GetEntryCount() == 2);
        assert(cache.GetUsedBytes() == 1024);

        // Touch frame 0 so frame 1 becomes LRU
        assert(cache.Get(0, 1001ull) != nullptr);

        // Adding frame 2 must evict frame 1
        cache.Put(2, 16, 16, 1003ull, std::vector<std::uint8_t>(512, 3));
        assert(cache.GetEntryCount() == 2);
        assert(cache.Get(1, 1002ull) == nullptr);
        assert(cache.Get(0, 1001ull) != nullptr);

        // Hash mismatch invalidates frame 0
        assert(cache.Get(0, 9999ull) == nullptr);
        assert(cache.GetEntryCount() == 1);
    }

    std::cout << "[PASS] RenderQueueAndCacheTests passed." << std::endl;
    return 0;
}
