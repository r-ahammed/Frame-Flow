#include "Procedural/Noise.hpp"
#include "Procedural/VoxelChunk.hpp"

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

    if (gFailures > 0) {
        std::cerr << "[ProceduralTests] " << gFailures << " assertion(s) failed.\n";
        return 1;
    }

    std::cout << "[ProceduralTests] All procedural & voxel assertions passed.\n";
    return 0;
}
