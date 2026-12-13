#include "moon/fiber.h"
#include "moon/logger/logger.h"
#include "moon/macros.h"
#include <fcntl.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#include <moon/fd_manager.h>
#include <moon/hook.h>
#include <moon/iomanager.h>
#include <moon/logger/log.h>

namespace {

const moon::LoggerPtr g_logger = MOON_LOG_NAME("system");

}

void test_sleep() {
    LOG_INFO << "----------------------";
    moon::IOManager iom(1, true, "main");
    iom.addTask([]() {
        moon::Fiber::ptr fb1 = moon::Fiber::GetThis();
        LOG_INFO << "sleep 1 start fd = " << fb1->getId();
        sleep(2);
        moon::Fiber::ptr fb2 = moon::Fiber::GetThis();
        LOG_INFO << "sleep 2 start fd = " << fb2->getId();
    });

    iom.addTask([]() {
        moon::Fiber::ptr fb1 = moon::Fiber::GetThis();
        LOG_INFO << "sleep 3 start fd = " << fb1->getId();
        sleep(3);
        moon::Fiber::ptr fb2 = moon::Fiber::GetThis();
        LOG_INFO << "sleep 4 start fd = " << fb2->getId();
    });
    iom.stop();
}

void test_sock() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    ASSERT_RETNONE(sock >= 0);
    bool is_sock_nonblock = fcntl(sock, F_GETFL) & O_NONBLOCK;
    if (is_sock_nonblock) {
        LOG_INFO << "current socket is nonblock";
    }
    auto ctx = moon::FdManager::Instance().get(sock);
    bool is_user_nonblock = ctx->getUserNonBlock();
    if (!is_user_nonblock) {
        LOG_INFO << "user intend is block";
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    inet_pton(AF_INET, "180.101.49.44", &addr.sin_addr.s_addr);
    LOG_INFO << "begin connect";
    int ret = connect(sock, (const sockaddr*)&addr, sizeof(addr));
    LOG_INFO << "connect ret = " << ret;
    if (ret) {
        LOG_INFO << " errno = " << errno;
        return;
    }
    const char data[] = "GET / HTTP/1.0\r\n\r\n";
    ret = send(sock, data, sizeof(data), 0);
    LOG_INFO << "send ret = " << ret;
    if (ret <= 0) {
        LOG_INFO << " errno = " << errno;
        return;
    }
    std::string buff;
    buff.resize(9182);
    ret = recv(sock, &buff[0], buff.size(), 0);
    LOG_INFO << "recv ret = " << ret;
    if (ret <= 0) {
        LOG_ERROR << " errno = " << errno;
        return;
    }
    buff.resize(ret);
    LOG_INFO << buff;
}

int main() {
    test_sleep();
    moon::IOManager iom(1, true, "main");
    iom.addTask(test_sock);
    iom.stop();
}
