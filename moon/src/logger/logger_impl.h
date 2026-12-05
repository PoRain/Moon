#ifndef MOON_SRC_LOGGER_LOGGER_IMPL_H
#define MOON_SRC_LOGGER_LOGGER_IMPL_H

#include <atomic>
#include <memory>
#include <moon/logger/logger.h>
#include <shared_mutex>
#include <vector>

#include "logger/formatter.h"
#include "logger/log_record.h"
#include "moon/logger/appender.h"
#include "moon/logger/log_level.h"

namespace moon {

class Logger::Impl {
public:
    explicit Impl(std::string name);
    [[nodiscard]] bool shouldLog(LogLevel::Level level) const noexcept;
    void submit(const detail::LogRecordView& record) noexcept;
    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;
    std::string_view getName() const noexcept;
    void setFormatter(std::shared_ptr<const detail::Formatter> formatter);
    std::shared_ptr<const detail::Formatter> getFormatter() const noexcept;
    void addAppender(AppenderPtr appender);
    void removeAppender(const AppenderPtr& appender);
    void clearAppenders();

    void flush();
    void sync();
    void setRoot(LoggerPtr root) noexcept;
private:
    std::string m_name;
    std::atomic<LogLevel::Level> m_level{LogLevel::Level::LOG_LV_DEBUG};
    mutable std::shared_mutex m_mutex;
    std::shared_ptr<const detail::Formatter> m_formatter;
    std::vector<AppenderPtr> m_appenders;
    LoggerPtr m_root;
};

namespace detail {

class LoggerAccess final {
public:
    static void Submit(Logger& logger, const LogRecordView& record) noexcept;
    static void SetRoot(Logger& logger, LoggerPtr& root) noexcept;
};

} // namespace detail

} // namespace moon

#endif