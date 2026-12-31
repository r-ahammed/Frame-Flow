#pragma once

#include "Assets/ModelImporter.hpp"

#include <cstddef>
#include <list>
#include <memory>
#include <string>
#include <unordered_map>

namespace frameflow::assets {

struct MemoryBudgetStats {
    std::size_t budgetBytes = 0;
    std::size_t usedBytes = 0;
    std::size_t entryCount = 0;
    std::size_t cacheHits = 0;
    std::size_t cacheMisses = 0;
    std::size_t evictions = 0;
};

/**
 * @brief Memory-bounded LRU asset cache for deduplicating imported 3D models
 *        and enforcing strict RAM budgets on 16 GB RAM / 4 GB VRAM systems.
 */
class AssetCache {
public:
    explicit AssetCache(std::size_t maxRamBudgetBytes = 512ull * 1024ull * 1024ull);

    static std::size_t EstimateModelBytes(const ImportedModel& model);

    std::shared_ptr<const ImportedModel> LoadOrGetModel(const std::string& filePath);
    bool PutModel(const std::string& key, ImportedModel model);
    std::shared_ptr<const ImportedModel> FindModel(const std::string& key);

    bool Evict(const std::string& key);
    std::size_t TrimUnused();
    void Clear();

    MemoryBudgetStats GetStats() const noexcept;

private:
    struct CacheEntry {
        std::shared_ptr<const ImportedModel> model;
        std::size_t byteSize = 0;
        std::list<std::string>::iterator lruIt;
    };

    void EvictIfNeeded(std::size_t incomingBytes);

    std::size_t budgetBytes_;
    std::size_t usedBytes_ = 0;
    std::size_t cacheHits_ = 0;
    std::size_t cacheMisses_ = 0;
    std::size_t evictions_ = 0;
    std::list<std::string> lruOrder_;
    std::unordered_map<std::string, CacheEntry> entries_;
};

}  // namespace frameflow::assets
