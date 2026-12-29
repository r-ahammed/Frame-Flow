#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace frameflow::core {

/**
 * @brief Manages periodic atomic-style autosave snapshots for crash recovery.
 *
 * Writes to a temporary file first and atomically replaces the recovery
 * snapshot so an unexpected termination mid-write cannot corrupt the previous
 * recovery file.
 */
class AutosaveManager {
public:
    explicit AutosaveManager(std::filesystem::path recoveryDirectory, double intervalSeconds = 60.0);

    void SetIntervalSeconds(double intervalSeconds);
    double GetIntervalSeconds() const noexcept { return intervalSeconds_; }

    void MarkDirty() noexcept { dirty_ = true; }
    void ClearDirty() noexcept { dirty_ = false; elapsedSeconds_ = 0.0; }
    bool IsDirty() const noexcept { return dirty_; }

    /**
     * @brief Advances the autosave timer when dirty and triggers a snapshot when due.
     * @return true if an autosave snapshot was written during this tick.
     */
    bool Tick(double deltaSeconds, const std::string& jsonPayload);

    /**
     * @brief Immediately writes an atomic recovery snapshot to disk.
     */
    bool ForceSave(const std::string& jsonPayload);

    bool HasRecoverySnapshot() const;
    std::optional<std::string> LoadRecoverySnapshot() const;
    void DiscardRecoverySnapshot();

    const std::filesystem::path& GetRecoveryFilePath() const noexcept { return recoveryFile_; }

private:
    std::filesystem::path recoveryDir_;
    std::filesystem::path recoveryFile_;
    std::filesystem::path tempFile_;
    double intervalSeconds_ = 60.0;
    double elapsedSeconds_ = 0.0;
    bool dirty_ = false;
};

}  // namespace frameflow::core
