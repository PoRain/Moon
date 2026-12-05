#ifndef MOON_INCLUDE_MOON_UTILS_STRING_UTILS_H
#define MOON_INCLUDE_MOON_UTILS_STRING_UTILS_H

#include "moon/export.h"
#include <string>
#include <string_view>
namespace moon {

class MOON_API StringUtils final {
public:
    StringUtils() = delete;
    [[nodiscard]] static std::string WStringToString(std::wstring_view text) noexcept;
    [[nodiscard]] static std::wstring StringToWString(std::string_view text) noexcept;
};

}

#endif