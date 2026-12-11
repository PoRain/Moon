#include <moon/logger/log_level.h>
#include <moon/macros.h>

#include <algorithm>

#include <array>
#include <cctype>

namespace moon {

std::string_view LogLevel::ToString(LogLevel::Level level) noexcept {
    switch(level) {
#define XX(name) case Level::LOG_LV_##name: return #name;
        MOON_LOG_LEVEL_LIST(XX)
#undef XX
    }
    return "UNKNOWN";
}

LogLevel::Level LogLevel::FromString(std::string_view value) noexcept {
    std::array<char, 6> normalized{};
    ASSERT_RETVAL(value.size() < normalized.size(), Level::LOG_LV_INFO);
    std::transform(value.begin(), value.end(), normalized.begin(), [](u8 character) {
        return static_cast<s8>(std::toupper(character));
    });
    const std::string_view upper_value(normalized.data(), value.size());
#define XX(name) if (upper_value == #name) return Level::LOG_LV_##name;
    MOON_LOG_LEVEL_LIST(XX)
#undef XX
    return LogLevel::Level::LOG_LV_OFF;
}

}