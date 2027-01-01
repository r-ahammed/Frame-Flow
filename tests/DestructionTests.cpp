#include "Procedural/DestructionEffects.hpp"

#include <cassert>
#include <iostream>

int main() {
    frameflow::scene::Scene scene;
    frameflow::procedural::FractureDebrisSystem debris;

    frameflow::procedural::FractureConfig cfg;
    cfg.impactOrigin = {0.0f, 1.5f, 0.0f};
    cfg.pieceCount = 10;
    cfg.floorY = 0.0f;
    cfg.seed = 99u;

    debris.TriggerFracture(scene, cfg);
    assert(debris.GetPieces().size() == 10);
    assert(debris.GetActiveCount() == 10);
    assert(scene.GetObjectCount() == 10);

    // Step simulation until debris settles on the ground
    for (int i = 0; i < 120; ++i) {
        debris.Update(scene, 0.05f);
    }

    assert(debris.GetActiveCount() == 0);
    for (const auto& piece : debris.GetPieces()) {
        const auto* obj = scene.FindObject(piece.objectId);
        assert(obj != nullptr);
        assert(obj->transform.GetPosition().y >= cfg.floorY);
        (void)obj;
    }

    debris.Clear(scene);
    assert(debris.GetPieces().empty());
    assert(scene.GetObjectCount() == 0);

    std::cout << "[PASS] DestructionTests passed." << std::endl;
    return 0;
}
