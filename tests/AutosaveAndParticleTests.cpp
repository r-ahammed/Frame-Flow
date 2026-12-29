#include "Core/AutosaveManager.hpp"
#include "Renderer/ParticleSystem.hpp"

#include <cassert>
#include <filesystem>
#include <iostream>

int main() {
    // 1. AutosaveManager crash recovery round-trip
    const std::filesystem::path tempDir =
        std::filesystem::temp_directory_path() / "frameflow_autosave_test";
    std::error_code ec;
    std::filesystem::remove_all(tempDir, ec);

    {
        frameflow::core::AutosaveManager autosave(tempDir, 5.0);
        assert(!autosave.HasRecoverySnapshot());
        assert(!autosave.Tick(10.0, "{\"empty\":true}"));  // Not dirty yet

        autosave.MarkDirty();
        assert(!autosave.Tick(2.0, "{\"scene\":\"draft1\"}"));  // Interval not reached
        assert(autosave.Tick(3.5, "{\"scene\":\"saved1\"}"));   // Triggers atomic snapshot
        assert(!autosave.IsDirty());
        assert(autosave.HasRecoverySnapshot());

        const auto loaded = autosave.LoadRecoverySnapshot();
        assert(loaded.has_value());
        assert(*loaded == "{\"scene\":\"saved1\"}");

        autosave.DiscardRecoverySnapshot();
        assert(!autosave.HasRecoverySnapshot());
    }

    std::filesystem::remove_all(tempDir, ec);

    // 2. ParticleSystem simulation & weather presets (CPU pool)
    {
        frameflow::renderer::ParticleSystem particles(128);
        particles.SetConfig(frameflow::renderer::ParticleEmitterConfig::FromPreset(
            frameflow::renderer::ParticlePreset::Rain));
        particles.EmitBurst(32);
        particles.Update(0.1f);
        assert(particles.GetActiveCount() > 0);
        assert(particles.GetActiveCount() <= 128);

        particles.Clear();
        assert(particles.GetActiveCount() == 0);
    }

    std::cout << "[PASS] AutosaveAndParticleTests passed." << std::endl;
    return 0;
}
