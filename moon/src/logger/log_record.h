#ifndef MOON_SRC_LOGGER_LOG_RECORD_H
#define MOON_SRC_LOGGER_LOG_RECORD_H

#include <chrono>
#include <moon/logger/log_level.h>
#include <moon/macros.h>

namespace moon::detail {

struct LogRecordView {
    LogLevel::Level m_level = LogLevel::Level::LOG_LV_DEBUG;
    std::string_view m_loggerName = "";
    std::string_view m_message = "";
    std::chrono::system_clock::time_point m_timestamp;
    std::chrono::steady_clock::duration m_elapsed; // 起服已过时间
    u64 m_threadId = 0; // 线程 ID
    u64 m_fiberId = 0; // 协程 ID
    std::string_view m_threadName = "";
    std::string_view m_fileName = "";
    std::string_view m_functionName = "";
    u32 m_line = 0;
};

}

#endif