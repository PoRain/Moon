#ifndef MOON_INCLUDE_MOON_UTILS_THREAD_UTILS_H
#define MOON_INCLUDE_MOON_UTILS_THREAD_UTILS_H

#include "moon/export.h"
#include "moon/types.h"
#include <string>
#include <string_view>
namespace moon {

[[nodiscard]] MOON_API u64 GetThreadId() noexcept;

MOON_API void SetThreadName(std::string name);

[[nodiscard]] MOON_API std::string_view GetThreadName() noexcept;

}

#endif