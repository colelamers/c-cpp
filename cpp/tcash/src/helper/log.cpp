#include <chrono>
#include <format>
#include <string_view>
#include <string>

#include "log.hpp"
#include "spdlog/spdlog.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "app_path.hpp"

// todo; header only?
namespace helper {
Log&
Log::instance() {
    // Logging by default without being explicit assumes Trace everything
    static Log l(1);
    return l;
}

Log&
Log::instance(int level) {
    static Log l(level);
    return l;
}

Log::Log(int level) :
    log_path_(app_path::GetProjectPath() / Log::default_dir_),
    log_file_fully_qualified_path_(
        LogFileFullyQualifiedDatePath(app_path::GetProjectName())),
    log_file_title_(app_path::GetProjectName()),
    log_level_(level)
{
        set_spdlog_level(log_level());
        // Set Console Pattern. This is how I like it.
        spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
}

std::string
Log::log_path() {
    // project_root/log
    return log_path_;
}

std::string
Log::log_file_fully_qualified_path() {
    return log_file_fully_qualified_path_;
}

void
Log::Debug(const std::string& message) {
    spdlog::log(spdlog::level::debug, message);
}

void
Log::DebugWf(const std::string& message) {
    WriteToFile(spdlog::level::debug, message);
}

void
Log::Trace(const std::string& message) {
    spdlog::log(spdlog::level::trace, message);
}

void
Log::TraceWf(const std::string& message) {
    WriteToFile(spdlog::level::trace, message);
}

void
Log::Critical(const std::string& message) {
    spdlog::log(spdlog::level::critical, message);
}
void
Log::CriticalWf(const std::string& message) {
    WriteToFile(spdlog::level::critical, message);
}

void
Log::Error(const std::string& message) {
    spdlog::log(spdlog::level::err, message);
}

void
Log::ErrorWf(const std::string& message) {
    WriteToFile(spdlog::level::err, message);
}

void
Log::InfoWf(const std::string& message) {
    WriteToFile(spdlog::level::info, message);
}

void
Log::Info(const std::string& message) {
    spdlog::log(spdlog::level::info, message);
}

void
Log::Warn(const std::string& message) {
    spdlog::log(spdlog::level::warn, message);
}

void
Log::WarnWf(const std::string& message) {
    WriteToFile(spdlog::level::warn, message);
}

void
Log::set_spdlog_level(int level) {
    switch (level){
        case 1:
            spdlog::set_level(spdlog::level::trace);
            break;
        case 2:
            spdlog::set_level(spdlog::level::debug);
            break;
        case 3:
            spdlog::set_level(spdlog::level::info);
            break;
        case 4:
            spdlog::set_level(spdlog::level::warn);
            break;
        case 5:
            spdlog::set_level(spdlog::level::err);
            break;
        case 6:
            spdlog::set_level(spdlog::level::critical);
            break;
        case 7:
            spdlog::set_level(spdlog::level::off);
            break;
        default:
            spdlog::set_level(spdlog::level::trace);
            break;
    }
}

spdlog::level::level_enum
Log::spdlog_level() {
    switch (log_level()) {
        case 1:
            return spdlog::level::trace;
        case 2:
            return spdlog::level::debug;
        case 3:
            return spdlog::level::info;
        case 4:
            return spdlog::level::warn;
        case 5:
            return spdlog::level::err;
        case 6:
            return spdlog::level::critical;
        case 7: // defualt off if not defined
        default:
            return spdlog::level::off;
    }
}

std::string
Log::LogFileFullyQualifiedDatePath(const std::string& log_title) {
    auto now = std::chrono::system_clock::now();
    // Convert now to local time zone
    std::chrono::zoned_time local_time{std::chrono::current_zone(), now};
    // Floor to days to get local midnight
    std::chrono::year_month_day ymd{
        floor<std::chrono::days>(local_time.get_local_time())};
    std::string date_str = std::format("{:%Y%m%d}", ymd);
    std::string log_filename = std::string(log_title) + "_" + date_str + ".log";
    std::filesystem::path final_path = app_path::GetProjectPath() / Log::default_dir_ / log_filename;
    return final_path.string();
}

void
Log::WriteToFile(spdlog::level::level_enum level, const std::string& message) {
    const auto path = LogFileFullyQualifiedDatePath(log_file_title());
    auto logger = spdlog::get(log_file_title());
    if (!logger) {
        app_path::CreateFile(path);
        logger = spdlog::basic_logger_mt(log_file_title(), path);
        logger->set_level(spdlog_level());
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v");
    }
    logger->log(level, std::string(message));
    logger->flush(); // ensure when done,, it writes to file
}

// todo; this can definitely be revised
std::string
Log::log_type(spdlog::level::level_enum level) {
    switch (level) {
        case spdlog::level::critical:
            return "CRITICAL";
        case spdlog::level::err:
            return "ERROR";
        case spdlog::level::warn:
            return "WARNING";
        case spdlog::level::info:
            return "INFO";
        case spdlog::level::debug:
            return "DEBUG";
        case spdlog::level::trace:
            return "TRACE";
        case spdlog::level::off:
            return "OFF";
        default:
            return "TYPE UNKNOWN! CRITICAL LOG ERROR!";
    }
}

int
Log::log_level() {
    return log_level_;
}

std::string
Log::time() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm buf;
#ifdef WIN32
    localtime_s(&buf, &in_time_t);
#else
    localtime_r(&in_time_t, &buf);
#endif
    // Get Milliseconds
    std::chrono::milliseconds ms = std::chrono::
    duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % std::chrono::milliseconds(1000);
    // todo; see if you can get rid of stream
    std::ostringstream timestamp;
    timestamp << std::put_time(&buf, "[%H:%M.")
                << std::setw(3)
                << std::setfill('0')
                << ms.count();
    return timestamp.str() + "]";
}

std::string
Log::log_file_title() {
    return log_file_title_;
}

void
Log::set_log_file_title(const std::string& name) {
    log_file_title_ = std::string(name);
}
}
