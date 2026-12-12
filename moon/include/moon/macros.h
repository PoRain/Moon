#ifndef MOON_INCLUDE_MOON_MACROS_H
#define MOON_INCLUDE_MOON_MACROS_H

#include <cassert>

#include <moon/logger/log.h>
#include <moon/utils/system_utils.h>

#define MOON_ASSERT(x) \
        if (!(x)) [[unlikely]] \
        { \
            MOON_LOG_FATAL(MOON_LOG_ROOT()) << __FILE__ << ":" << __LINE__ << " ASSERT FAILED: " << #x << "\nStacktrace:\n" << moon::GetBacktrace(); \
            assert(x); \
        }

#define MOON_ASSERT2(x, w) \
        if (!(x)) [[unlikely]] \
        { \
            MOON_LOG_FATAL(MOON_LOG_ROOT()) << __FILE__ << ":" << __LINE__ << " ASSERT " << #x << " failed. [" << w << "].\n\nStacktrace:\n" << moon::GetBacktrace(); \
            assert(x); \
        }

// do while 和 if else 的写法是为了避免 dangling else，避免宏展开后 if else 匹配歧义造成的逻辑错误
#define ASSERT_RETVAL(x, val) \
        do { \
            if (x) [[likely]] break; \
            MOON_ASSERT(x); \
            return val; \
        } while(0)

#define ASSERT_RETVAL2(x, val, info) \
        do { \
            if (x) [[likely]] break; \
            MOON_ASSERT2(x, info); \
            return val; \
        } while(0)

#define ASSERT_RETNONE(x) \
        do { \
            if(x) [[likely]] break; \
            MOON_ASSERT(x); \
            return; \
        } while(0)

#define ASSERT_RETNONE2(x, info) \
        do { \
            if(x) [[likely]] break; \
            MOON_ASSERT2(x, info); \
            return; \
        } while(0)

#define ASSERT_NOEFFECT(x) \
        do { \
            if (x) [[likely]] break; \
            MOON_ASSERT(x); \
        } while(0)

#define ASSERT_NOEFFECT2(x, info) \
        do { \
            if (x) [[likely]] break; \
            MOON_ASSERT2(x, info); \
        } while(0)

#define ASSERT_CONTINUE(x) \
        if (!(x)) [[unlikely]] { \
            MOON_ASSERT(x); \
            continue; \
        } else {}

#define ASSERT_CONTINUE2(x, info) \
        if (!(x)) [[unlikely]] { \
            MOON_ASSERT2(x, info); \
            continue; \
        } else {}

#define ASSERT_BREAK(x) \
        if (!(x)) [[unlikely]] { \
            MOON_ASSERT(x); \
            break; \
        } else {}

#define ASSERT_BREAK2(x, info) \
        if (!(x)) [[unlikely]] { \
            MOON_ASSERT2(x, info); \
            break; \
        } else {}

#define DISALLOW_COPY_AND_MOVE(XX) \
    XX(const XX&) = delete; \
    XX& operator=(const XX&) = delete; \
    XX(XX&&) = delete; \
    XX& operator=(XX&&) = delete

#define DISALLOW_COPY(XX) \
    XX(const XX&) = delete; \
    XX& operator=(const XX&) = delete; \

#define DISALLOW_MOVE(XX) \
    XX(XX&&) = delete; \
    XX& operator=(XX&&) = delete
    
#endif