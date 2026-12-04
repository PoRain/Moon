#ifndef MOON_INCLUDE_MOON_MUTEX_H
#define MOON_INCLUDE_MOON_MUTEX_H

#if defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>
#elif defined(__aarch64__) || defined(__arm__)
#include <arm_acle.h>
#endif

#if defined(__linux__) && defined(__GLIBC__)
#include <pthread.h>
#else
#include <atomic>
#include <mutex>
#endif

inline void cpu_relax() noexcept {
#if defined (__x86_64__) || defined (__i386__)
    _mm_pause();
#elif defined (__aarch64__) || defined (__arm__)
    __asm__ __volatile__("yield" ::: "memory");
#endif
}

namespace moon {

#if defined (__linux__) && defined (__GLIBC__)
class Spinlock {
public:
    Spinlock() noexcept {
        pthread_spin_init(&m_mutex, PTHREAD_PROCESS_PRIVATE);
    }

    ~Spinlock() noexcept {
        pthread_spin_destroy(&m_mutex);
    }

    Spinlock(const Spinlock&) = delete;
    Spinlock& operator=(const Spinlock&) = delete;

    void lock() noexcept {
        pthread_spin_lock(&m_mutex);
    }

    void unlock() noexcept {
        pthread_spin_unlock(&m_mutex);
    }
private:
    pthread_spinlock_t m_mutex{};
};

#else
class Spinlock {
public:
    Spinlock() noexcept = default;
    ~Spinlock() noexcept = default;

    Spinlock(const Spinlock&) = delete;
    Spinlock& operator=(const Spinlock&) = delete;

    void lock() noexcept {
        while(m_mutex.test_and_set(std::memory_order_acquire)) {
            while(m_mutex.test(std::memory_order_relaxed)) {
                cpu_relax();
            }
        }
    }

    [[nodiscard]] bool try_lock() noexcept {
        return !m_mutex.test_and_set(std::memory_order_acquire);
    }

    void unlock() noexcept {
        m_mutex.clear(std::memory_order_release);
    }
private:
    std::atomic_flag m_mutex = ATOMIC_FLAG_INIT;
};
#endif

}

#endif