#ifndef MOON_INCLUDE_MOON_IOMANAGER_H
#define MOON_INCLUDE_MOON_IOMANAGER_H

#include "moon/macros.h"
#include <cstddef>
#include <functional>
#include <moon/export.h>
#include <memory>
#include <moon/schedule.h>
#include <moon/timer.h>

namespace moon {

class MOON_API IOManager : public Scheduler, public TimerManager {
public:
    using ptr = std::shared_ptr<IOManager>;
    enum class Event : u32 {
        NONE = 0x0,
        READ = 0x1,
        WRITE = 0x4,
    };

    explicit IOManager(std::size_t threads = 1, bool use_caller = true, const std::string& name = "");
    ~IOManager() override;
    DISALLOW_COPY_AND_MOVE(IOManager);

    int addEvent(int fd, Event event, std::function<void()> callback = {});
    bool delEvent(int fd, Event event);
    bool cancelEvent(int fd, Event event);
    bool cancelAll(int fd);

    static bool CancelFdAcrossManagers(int fd);
    [[nodiscard]] static bool CancelEventAcrossManagers(int fd, Event event);

    [[nodiscard]] static IOManager* GetThis() noexcept;

    [[nodiscard]] u64 registerCancellationAction(std::function<void()> action);
    void unregisterCancellationAction(u64 key) noexcept;
    [[nodiscard]] bool isShuttingDown() const noexcept;
protected:
    void tickle() override;
    [[nodiscard]] bool canStop() override;
    void idle() override;
    void onTimerInsertedAtFront() override;
    [[nodiscard]] bool canStop(u64& timeout);
private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace moon

#endif