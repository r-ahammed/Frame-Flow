#include "Assets/AssetCache.hpp"

#include <cassert>
#include <iostream>

namespace {
frameflow::assets::ImportedModel MakeDummyModel(const std::string& name, std::size_t vertexCount) {
    frameflow::assets::ImportedModel model;
    model.sourcePath = name;
    frameflow::assets::ImportedMeshData mesh;
    mesh.name = name + "_mesh";
    mesh.vertices.resize(vertexCount);
    mesh.indices.resize(vertexCount, 0u);
    model.meshes.push_back(std::move(mesh));
    return model;
}
}  // namespace

int main() {
    using namespace frameflow::assets;

    auto m1 = MakeDummyModel("hero.glb", 20);
    const std::size_t m1Bytes = AssetCache::EstimateModelBytes(m1);
    AssetCache cache(m1Bytes * 2 + 64);

    assert(cache.PutModel("hero.glb", std::move(m1)));
    assert(cache.PutModel("tree.glb", MakeDummyModel("tree.glb", 20)));
    assert(cache.GetStats().entryCount == 2);

    // Hold a shared reference to hero.glb and touch it in LRU
    auto pinnedHero = cache.FindModel("hero.glb");
    assert(pinnedHero != nullptr);
    assert(cache.GetStats().cacheHits == 1);

    // Inserting a third model must evict tree.glb (LRU)
    assert(cache.PutModel("rock.glb", MakeDummyModel("rock.glb", 20)));
    assert(cache.FindModel("tree.glb") == nullptr);
    assert(cache.GetStats().evictions >= 1);

    // TrimUnused removes rock.glb (refcount 1) but keeps hero.glb? Wait: FindModel returned shared_ptr,
    // pinnedHero still has refcount >= 2 while rock.glb has refcount 1!
    const std::size_t trimmed = cache.TrimUnused();
    assert(trimmed == 1);
    assert(cache.GetStats().entryCount == 1);

    std::cout << "[PASS] AssetCacheTests passed." << std::endl;
    return 0;
}
