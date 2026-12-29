#pragma once

#include <string_view>

namespace frameflow::core {

enum class LogLevel {
    Info,
    Warn,
    Error
};

/**
 * @brief Writes a formatted log line to stdout (Info/Warn) or stderr (Error).
 */
void Log(LogLevel level, std::string_view category, std::string_view message);

inline void LogInfo(std::string_view category, std::string_view message) {
    Log(LogLevel::Info, category, message);
}

inline void LogWarn(std::string_view category, std::string_view message) {
    Log(LogLevel::Warn, category, message);
}

inline void LogError(std::string_view category, std::string_view message) {
    Log(LogLevel::Error, category, message);
}

}  // namespace frameflow::core
