#ifndef MOON_INCLUDE_MOON_LOGGER_APPENDER_H
#define MOON_INCLUDE_MOON_LOGGER_APPENDER_H

#include <memory>
#include <moon/export.h>
#include <moon/logger/log_level.h>

namespace moon {

namespace detail {

class AppenderAccess;

} // namespace moon::detail

class MOON_API Appender final {
public:
    class Impl;
    ~Appender() = default;
    Appender(const Appender&) = delete;
    Appender& operator=(const Appender&) = delete;
    Appender(Appender&&) = delete;
    Appender& operator=(Appender&&) = delete;

    void setLevel(LogLevel::Level level) noexcept;
    [[nodiscard]] LogLevel::Level getLevel() const noexcept;

    void flush();
    void sync();

private:
    explicit Appender(std::unique_ptr<Impl> Impl) noexcept;
    std::unique_ptr<Impl> m_impl;
    friend class detail::AppenderAccess;
};

using AppenderPtr = std::shared_ptr<Appender>;

[[nodiscard]] MOON_API AppenderPtr MakeStdoutAppender();
[[nodiscard]] MOON_API AppenderPtr MakeFileAppender(std::string file_name);

} // namespace moon
#endif