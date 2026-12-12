#ifndef MOON_INCLUDE_MOON_TIMER_H
#define MOON_INCLUDE_MOON_TIMER_H

#include "moon/export.h"
#include "moon/macros.h"
#include "moon/types.h"

#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <vector>
namespace moon {

class TimerManager;
class MOON_API Timer final : public std::enable_shared_from_this<Timer> {
public:
    using ptr = std::shared_ptr<Timer>;
    using Callback = std::function<void()>;
    using Clock = std::chrono::steady_clock;
    using Duration = std::chrono::milliseconds;

    bool cancel();
    bool refresh();
    bool reset(Duration interval, bool from_now);
    bool reset(u64 millisecondes, bool from_now);

private:
    friend class TimerManager;
    struct Comparator;
    Timer(Duration interval, Callback callback, bool recurring, TimerManager* manager);
private:
    Duration m_interval{Duration::zero()};
    Clock::time_point m_next{};
    Callback m_callback;
    std::atomic<TimerManager*> m_manager{nullptr};
    bool m_recurring{false};
};

class MOON_API TimerManager {
public:
    using Clock = Timer::Clock;
    using Duration = Timer::Duration;
    using Callback = Timer::Callback;

    TimerManager();
    virtual ~TimerManager();

    DISALLOW_COPY_AND_MOVE(TimerManager);

    Timer::ptr addTimer(Duration interval, Callback callback, bool recurring = false);
    Timer::ptr addTimer(u64 millisecondes, Callback callback, bool recurring = false);

    Timer::ptr addConditionTimer(Duration interval, Callback callback, std::weak_ptr<void> condition, bool recurring = false);
    Timer::ptr addConditionTimer(u64 millisecondes, Callback callback, std::weak_ptr<void> condition, bool recurring = false);

    [[nodiscard]] std::optional<Duration> getNextTimeout() const;
    [[nodiscard]] u64 getNextTimer() const;
    
    void listExpiredCb(std::vector<Callback>& callbacks);
    [[nodiscard]] bool hasTimer() const;
    void cancelAllTimers();

    bool cancel(const Timer::ptr& timer);
    bool refresh(const Timer::ptr& timer);
    bool reset(const Timer::ptr& timer, Duration interval, bool from_now);
    bool reset(const Timer::ptr& timer, u64 millisecondes, bool from_now);
protected:
    virtual void onTimerInsertedAtFront() = 0;
private:
    friend class Timer;
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace moon

#endif