#ifndef MOON_INCLUDE_MOON_UTILS_SYSTEM_UTILS_H
#define MOON_INCLUDE_MOON_UTILS_SYSTEM_UTILS_H

#include <moon/macros.h>
#include <chrono>
#include <moon/export.h>

namespace moon {
[[nodiscard]] MOON_API std::chrono::steady_clock::duration GetElapsedTime() noexcept;

[[nodiscard]] MOON_API u64 GetFiberId() noexcept;

}
#endif