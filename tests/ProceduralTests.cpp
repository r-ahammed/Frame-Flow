#include "Procedural/Noise.hpp"
#include "Procedural/VoxelChunk.hpp"
#include "Procedural/VoxelChunkManager.hpp"

#include <iostream>
#include <vector>

namespace {

int gFailures = 0;

void Expect(bool condition, const char* expr) {
    if (!condition) {
        std::cerr << "[FAIL] " << expr << '\n';
        ++gFailures;
    }
}

}  // namespace

int main() {
    using namespace frameflow::procedural;
    using namespace frameflow::renderer;

    // 1. SeededRng determinism
    SeededRng rng1(4242);
    SeededRng rng2(4242);
    Expect(rng1.NextU64() == rng2.NextU64(), "Same seed produces identical first PRNG output");
    Expect(rng1.NextU64() == rng2.NextU64(), "Same seed produces identical second PRNG output");

    // 2. Perlin & FBM determinism
    PerlinNoise p1(999);
    PerlinNoise p2(999);
    Expect(p1.Fbm2D(1.23f, 4.56f) == p2.Fbm2D(1.23f, 4.56f), "Perlin Fbm2D is deterministic for same seed");

    // 3. VoxelChunk face-culling efficiency (2x2x2 solid cube = 8 blocks = 48 raw faces -> only 24 exterior faces)
    VoxelChunk chunk;
    for (int y = 0; y < 2; ++y) {
        for (int z = 0; z < 2; ++z) {
            for (int x = 0; x < 2; ++x) {
                chunk.SetBlock(x, y, z, BlockType::Stone);
            }
        }
    }
    std::vector<Vertex> verts;
    std::vector<uint32_t> indices;
    chunk.BuildMeshData(verts, indices);
    Expect(indices.size() == 24 * 6, "2x2x2 solid voxel block culls internal faces (24 exterior faces)");

    // 4. Deterministic terrain generation
    VoxelChunk t1;
    VoxelChunk t2;
    t1.GenerateTerrain(0, 0, 12345);
    t2.GenerateTerrain(0, 0, 12345);
    std::vector<Vertex> tv1, tv2;
    std::vector<uint32_t> ti1, ti2;
    t1.BuildMeshData(tv1, ti1);
    t2.BuildMeshData(tv2, ti2);
    Expect(!tv1.empty() && tv1.size() == tv2.size() && ti1.size() == ti2.size(),
           "Deterministic terrain chunk generates identical mesh sizes");

    // 5. VoxelChunkManager streaming, dirty remeshing & LRU eviction
    VoxelChunkManager manager(777, 10);
    const size_t initialCreated = manager.UpdateFocus({0.0f, 0.0f, 0.0f}, 1);
    Expect(initialCreated == 9, "UpdateFocus(radius=1) creates 3x3=9 chunks");
    Expect(manager.LoadedChunkCount() == 9, "Manager holds 9 chunks within budget 10");
    Expect(manager.DirtyChunkCount() == 0, "UpdateFocus remeshes all dirty chunks");

    manager.SetBlockWorld(-1, 20, -1, BlockType::Stone);
    Expect(manager.GetBlockWorld(-1, 20, -1) == BlockType::Stone, "Negative world coordinate maps to chunk (-1,-1)");
    Expect(manager.DirtyChunkCount() == 1, "Editing a block marks only its owning chunk dirty");
    Expect(manager.RebuildDirtyChunks() == 1, "RebuildDirtyChunks remeshes the edited chunk");
    Expect(manager.DirtyChunkCount() == 0, "Dirty count returns to 0 after rebuild");

    manager.UpdateFocus({160.0f, 0.0f, 160.0f}, 1);
    Expect(manager.LoadedChunkCount() == 10, "LRU eviction caps loaded chunks at maxCachedChunks (10)");
    Expect(manager.EstimatedMemoryBytes() > 0, "EstimatedMemoryBytes reports non-zero chunk memory footprint");

    if (gFailures > 0) {
        std::cerr << "[ProceduralTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[ProceduralTests] All procedural & voxel assertions passed.\n";
    return 0;
}
