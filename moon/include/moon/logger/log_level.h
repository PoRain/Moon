#ifndef MOON_INCLUDE_MOON_LOGLEVEL_H
#define MOON_INCLUDE_MOON_LOGLEVEL_H

#include "moon/macros.h"
#include <string_view>

#include <moon/export.h>

namespace moon {

#define MOON_LOG_LEVEL_LIST(XX) \
    XX(DEBUG) \
    XX(INFO) \
    XX(WARN) \
    XX(ERROR) \
    XX(FATAL) \
    XX(OFF)

class MOON_API LogLevel final {
public:
    enum class Level : u8 {
        LOG_LV_DEBUG = 1,
        LOG_LV_INFO = 2,
        LOG_LV_WARN = 3,
        LOG_LV_ERROR = 4, // 操作失败或功能异常，需要检查处理
        LOG_LV_FATAL = 5, // 严重故障，程序继续执行存在较大问题
        LOG_LV_OFF = 6, // 关闭日志记录
    };

    [[nodiscard]] static std::string_view ToString(Level level) noexcept;

    [[nodiscard]] static LogLevel::Level FromString(std::string_view value) noexcept;

};
    
}

#endif