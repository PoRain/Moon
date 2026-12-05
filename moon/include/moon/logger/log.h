#ifndef MOON_INCLUDE_MOON_LOGGER_LOG_H
#define MOON_INCLUDE_MOON_LOGGER_LOG_H

#include "moon/logger/log_level.h"
#include "moon/logger/logger.h"
#include "moon/macros.h"
#include <cstddef>
#include <moon/export.h>
#include <ostream>
#include <string_view>

namespace moon::detail {

class MOON_API LogLine final {
public:
    LogLine(Logger& logger, LogLevel::Level level, u32 line, std::string_view file_name);
    ~LogLine() noexcept;
    LogLine(const LogLine&) = delete;
    LogLine& operator=(const LogLine&) = delete;
    LogLine(LogLine&&) = delete;
    LogLine& operator=(LogLine&&) = delete;

    [[nodiscard]] std::ostream& stream() noexcept;
private:
    struct Impl;

    static constexpr std::size_t LOG_LINE_IMPL_SIZE = 1024;
    alignas(std::max_align_t) std::byte m_implStorage[LOG_LINE_IMPL_SIZE];

    [[nodiscard]] Impl& getImpl() noexcept;
};

MOON_API void LogPrintf(Logger& logger, LogLevel::Level level, u32 line, std::string_view file_name, const char* format, ...);

}

#define MOON_LOG_LEVEL(logger, level) \
    if(auto moon_log_logger = (logger); !moon_log_logger) {} \
    else if (const auto moon_log_level = (level); !moon_log_logger->shouldLog(moon_log_level)) {} \
    else moon::detail::LogLine(*moon_log_logger, moon_log_level, __LINE__, __FILE__).stream()

#define MOON_LOG_DEBUG(logger) MOON_LOG_LEVEL((logger), moon::LogLevel::Level::LOG_LV_DEBUG)
#define MOON_LOG_INFO(logger) MOON_LOG_LEVEL((logger), moon::LogLevel::Level::LOG_LV_INFO)
#define MOON_LOG_WARN(logger) MOON_LOG_LEVEL((logger), moon::LogLevel::Level::LOG_LV_WARN)
#define MOON_LOG_ERROR(logger) MOON_LOG_LEVEL((logger), moon::LogLevel::Level::LOG_LV_ERROR)
#define MOON_LOG_FATAL(logger) MOON_LOG_LEVEL((logger), moon::LogLevel::Level::LOG_LV_FATAL)

#define MOON_LOG_FMT_LEVEL(logger, level, format, ...) \
    if(auto moon_log_logger = (logger); !moon_log_logger) {} \
    else if (const auto moon_log_level = (level); !moon_log_logger->shouldLog(moon_log_level)) {} \
    else moon::detail::LogPrintf(*moon_log_logger, moon_log_level, __LINE__, __FILE__, (format) __VA_OPT__(,) __VA_ARGS__)

#define MOON_LOG_FMT_DEBUG(logger, format, ...) MOON_LOG_FMT_LEVEL((logger), moon::LogLevel::Level::LOG_LV_DEBUG, (format) __VA_OPT__(,) __VA_ARGS__)
#define MOON_LOG_FMT_INFO(logger, format, ...) MOON_LOG_FMT_LEVEL((logger), moon::LogLevel::Level::LOG_LV_INFO, (format) __VA_OPT__(,) __VA_ARGS__)
#define MOON_LOG_FMT_WARN(logger, format, ...) MOON_LOG_FMT_LEVEL((logger), moon::LogLevel::Level::LOG_LV_WARN, (format) __VA_OPT__(,) __VA_ARGS__)
#define MOON_LOG_FMT_ERROR(logger, format, ...) MOON_LOG_FMT_LEVEL((logger), moon::LogLevel::Level::LOG_LV_ERROR, (format) __VA_OPT__(,) __VA_ARGS__)
#define MOON_LOG_FMT_FATAL(logger, format, ...) MOON_LOG_FMT_LEVEL((logger), moon::LogLevel::Level::LOG_LV_FATAL, (format) __VA_OPT__(,) __VA_ARGS__)

#define MOON_LOG_ROOT() moon::GetRootLogger()
#define MOON_LOG_NAME(name) moon::GetLogger((name))

#define LOG_DEBUG MOON_LOG_DEBUG(g_logger)
#define LOG_INFO MOON_LOG_INFO(g_logger)
#define LOG_WARN MOON_LOG_WARN(g_logger)
#define LOG_ERROR MOON_LOG_ERROR(g_logger)
#define LOG_FATAL MOON_LOG_FATAL(g_logger)

#define LOG_FMT_DEBUG(format, ...) MOON_LOG_FMT_LEVEL(g_logger, moon::LogLevel::Level::LOG_LV_DEBUG, (format) __VA_OPT__(,) __VA_ARGS__)
#define LOG_FMT_INFO(format, ...) MOON_LOG_FMT_LEVEL(g_logger, moon::LogLevel::Level::LOG_LV_INFO, (format) __VA_OPT__(,) __VA_ARGS__)
#define LOG_FMT_WARN(format, ...) MOON_LOG_FMT_LEVEL(g_logger, moon::LogLevel::Level::LOG_LV_WARN, (format) __VA_OPT__(,) __VA_ARGS__)
#define LOG_FMT_ERROR(format, ...) MOON_LOG_FMT_LEVEL(g_logger, moon::LogLevel::Level::LOG_LV_ERROR, (format) __VA_OPT__(,) __VA_ARGS__)
#define LOG_FMT_FATAL(format, ...) MOON_LOG_FMT_LEVEL(g_logger, moon::LogLevel::Level::LOG_LV_FATAL, (format) __VA_OPT__(,) __VA_ARGS__)

#endif