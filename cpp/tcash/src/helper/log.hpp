#pragma once

#include <string>
#include <filesystem> 
#include "spdlog/spdlog.h"

namespace helper {
class Log {
public:
    // Singleton
    static Log& instance();
    static Log& instance(int level);
    Log(const Log&) = delete;
    Log(Log&&) = delete;
    Log& operator=(const Log&) = delete;
    Log& operator=(Log&&) = delete;
    void Critical(const std::string& message);
    void CriticalWf(const std::string& message);
    void Debug(const std::string& message);
    void DebugWf(const std::string& message);
    void Error(const std::string& message);
    void ErrorWf(const std::string& message);
    void Info(const std::string& message);
    void InfoWf(const std::string& message);
    void Trace(const std::string& message);
    void TraceWf(const std::string& message);
    void Warn(const std::string& message);
    void WarnWf(const std::string& message);
    spdlog::level::level_enum spdlog_level();
    std::string log_path();
    std::string log_file_fully_qualified_path();
    std::string LogFileFullyQualifiedDatePath(
        const std::string& log_file_title);
    std::string time();
    std::string log_type(spdlog::level::level_enum level);
    int log_level();
    std::string log_file_title();
private:
    void set_spdlog_level(int level);
    void set_log_file_title(const std::string& name);
    Log(int level);
    static constexpr std::string default_dir_ = "logs";
    std::filesystem::path log_path_;
    std::filesystem::path log_file_fully_qualified_path_;
    std::string log_file_title_;
    int log_level_;
    void WriteToFile(spdlog::level::level_enum loglev, const std::string& message);
};
}
