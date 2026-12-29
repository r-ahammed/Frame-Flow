#include "Core/AutosaveManager.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>

namespace frameflow::core {

AutosaveManager::AutosaveManager(std::filesystem::path recoveryDirectory, double intervalSeconds)
    : recoveryDir_(std::move(recoveryDirectory)),
      recoveryFile_(recoveryDir_ / "autosave_recovery.json"),
      tempFile_(recoveryDir_ / "autosave_recovery.tmp"),
      intervalSeconds_(std::max(1.0, intervalSeconds)) {}

void AutosaveManager::SetIntervalSeconds(double intervalSeconds) {
    intervalSeconds_ = std::max(1.0, intervalSeconds);
}

bool AutosaveManager::Tick(double deltaSeconds, const std::string& jsonPayload) {
    if (!dirty_ || deltaSeconds <= 0.0) {
        return false;
    }

    elapsedSeconds_ += deltaSeconds;
    if (elapsedSeconds_ < intervalSeconds_) {
        return false;
    }

    if (ForceSave(jsonPayload)) {
        elapsedSeconds_ = 0.0;
        dirty_ = false;
        return true;
    }
    return false;
}

bool AutosaveManager::ForceSave(const std::string& jsonPayload) {
    std::error_code ec;
    if (!recoveryDir_.empty()) {
        std::filesystem::create_directories(recoveryDir_, ec);
        if (ec) {
            return false;
        }
    }

    {
        std::ofstream out(tempFile_, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) {
            return false;
        }
        out.write(jsonPayload.data(), static_cast<std::streamsize>(jsonPayload.size()));
        out.flush();
        if (!out.good()) {
            return false;
        }
    }

    std::filesystem::rename(tempFile_, recoveryFile_, ec);
    if (ec) {
        // Fallback for filesystems where rename over existing fails.
        std::filesystem::remove(recoveryFile_, ec);
        ec.clear();
        std::filesystem::rename(tempFile_, recoveryFile_, ec);
        if (ec) {
            return false;
        }
    }

    return true;
}

bool AutosaveManager::HasRecoverySnapshot() const {
    std::error_code ec;
    return std::filesystem::exists(recoveryFile_, ec) && !ec;
}

std::optional<std::string> AutosaveManager::LoadRecoverySnapshot() const {
    if (!HasRecoverySnapshot()) {
        return std::nullopt;
    }

    std::ifstream in(recoveryFile_, std::ios::binary);
    if (!in.is_open()) {
        return std::nullopt;
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

void AutosaveManager::DiscardRecoverySnapshot() {
    std::error_code ec;
    std::filesystem::remove(tempFile_, ec);
    std::filesystem::remove(recoveryFile_, ec);
    dirty_ = false;
    elapsedSeconds_ = 0.0;
}

}  // namespace frameflow::core
