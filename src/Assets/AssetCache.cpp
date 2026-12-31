#include "Assets/AssetCache.hpp"

#include <algorithm>

namespace frameflow::assets {

AssetCache::AssetCache(std::size_t maxRamBudgetBytes)
    : budgetBytes_(std::max<std::size_t>(1024, maxRamBudgetBytes)) {}

std::size_t AssetCache::EstimateModelBytes(const ImportedModel& model) {
    std::size_t total = sizeof(ImportedModel) + model.sourcePath.capacity();
    for (const auto& mesh : model.meshes) {
        total += sizeof(ImportedMeshData) + mesh.name.capacity() + mesh.diffuseTexturePath.capacity();
        total += mesh.vertices.size() * sizeof(renderer::Vertex);
        total += mesh.indices.size() * sizeof(uint32_t);
    }
    return total;
}

std::shared_ptr<const ImportedModel> AssetCache::LoadOrGetModel(const std::string& filePath) {
    if (auto existing = FindModel(filePath)) {
        return existing;
    }

    ImportedModel loaded;
    if (!ModelImporter::LoadFromFile(filePath, loaded)) {
        return nullptr;
    }

    PutModel(filePath, std::move(loaded));
    return FindModel(filePath);
}

bool AssetCache::PutModel(const std::string& key, ImportedModel model) {
    if (key.empty()) {
        return false;
    }

    const std::size_t bytes = EstimateModelBytes(model);
    if (bytes > budgetBytes_) {
        return false;
    }

    Evict(key);
    EvictIfNeeded(bytes);

    lruOrder_.push_front(key);
    CacheEntry entry;
    entry.model = std::make_shared<const ImportedModel>(std::move(model));
    entry.byteSize = bytes;
    entry.lruIt = lruOrder_.begin();

    usedBytes_ += bytes;
    entries_.emplace(key, std::move(entry));
    return true;
}

std::shared_ptr<const ImportedModel> AssetCache::FindModel(const std::string& key) {
    auto it = entries_.find(key);
    if (it == entries_.end()) {
        ++cacheMisses_;
        return nullptr;
    }

    ++cacheHits_;
    lruOrder_.splice(lruOrder_.begin(), lruOrder_, it->second.lruIt);
    return it->second.model;
}

bool AssetCache::Evict(const std::string& key) {
    auto it = entries_.find(key);
    if (it == entries_.end()) {
        return false;
    }
    usedBytes_ -= it->second.byteSize;
    lruOrder_.erase(it->second.lruIt);
    entries_.erase(it);
    ++evictions_;
    return true;
}

std::size_t AssetCache::TrimUnused() {
    std::size_t removed = 0;
    for (auto it = entries_.begin(); it != entries_.end();) {
        if (it->second.model.use_count() == 1) {
            usedBytes_ -= it->second.byteSize;
            lruOrder_.erase(it->second.lruIt);
            it = entries_.erase(it);
            ++evictions_;
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

void AssetCache::Clear() {
    entries_.clear();
    lruOrder_.clear();
    usedBytes_ = 0;
}

MemoryBudgetStats AssetCache::GetStats() const noexcept {
    return {
        budgetBytes_,
        usedBytes_,
        entries_.size(),
        cacheHits_,
        cacheMisses_,
        evictions_
    };
}

void AssetCache::EvictIfNeeded(std::size_t incomingBytes) {
    while (!lruOrder_.empty() && (usedBytes_ + incomingBytes > budgetBytes_)) {
        const std::string oldestKey = lruOrder_.back();
        Evict(oldestKey);
    }
}

}  // namespace frameflow::assets
