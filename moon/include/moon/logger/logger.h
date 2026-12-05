#ifndef MOON_INCLUDE_MOON_LOGGER_LOGGER_H
#define MOON_INCLUDE_MOON_LOGGER_LOGGER_H

#include <memory>
#include <string>
#include <string_view>

#include <moon/export.h>
#include <moon/logger/appender.h>
#include <moon/logger/log_level.h>

namespace moon {

namespace detail {

class LoggerAccess;

} // namespace moon::detail

class MOON_API Logger final {
public:
    class Impl;
    explicit Logger(std::string name = "root");
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    Logger(Logger&&) = delete;
    Logger& operator=(Logger&&) = delete;

    [[nodiscard]] bool shouldLog(LogLevel::Level level) const noexcept;

    void setLevel(LogLevel::Level level) noexcept;

    [[nodiscard]] LogLevel::Level getLevel() const noexcept;
    [[nodiscard]] std::string_view getName() const noexcept;
    void setFormatter(std::string_view pattern);
    [[nodiscard]] std::string getFormatterPattern() const;
    void addAppender(AppenderPtr appender);
    void removeAppender(const AppenderPtr& appender);
    void clearAppenders();

    void flush();
    void sync();
private:
    std::unique_ptr<Impl> m_impl;
    friend detail::LoggerAccess;
};

using LoggerPtr = std::shared_ptr<Logger>;

[[nodiscard]] MOON_API LoggerPtr GetRootLogger();
[[nodiscard]] MOON_API LoggerPtr GetLogger(std::string_view name);

} // namespace moon

#endif