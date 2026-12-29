#include "Core/Logger.hpp"

#include <iostream>

namespace frameflow::core {

namespace {

std::string_view LevelTag(LogLevel level) {
    switch (level) {
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warn:
            return "WARN";
        case LogLevel::Error:
            return "ERROR";
    }
    return "INFO";
}

}  // namespace

void Log(LogLevel level, std::string_view category, std::string_view message) {
    std::ostream& out = (level == LogLevel::Error) ? std::cerr : std::cout;
    out << '[' << LevelTag(level) << "] [" << category << "] " << message << '\n';
}

}  // namespace frameflow::core
