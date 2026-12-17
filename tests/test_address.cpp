#include "moon/logger/logger.h"
#include "moon/types.h"
#include <cstddef>
#include <map>
#include <moon/address.h>
#include <moon/logger/log.h>
#include <string>
#include <vector>

namespace {

const moon::LoggerPtr g_logger = MOON_LOG_NAME("system");

}

void test_address() {
    std::vector<moon::Address::ptr> addrs;
    bool v = moon::Address::Lookup(addrs, "www.baidu.com");
    if (!v) {
        LOG_ERROR << "Lookup failed";
        return;
    }
    for (size_t i = 0; i < addrs.size(); ++i) {
        LOG_INFO << i << " - " << addrs[i]->toString();
    }
}

void test_iface() {
    std::multimap<std::string, std::pair<moon::Address::ptr, u32>> results;
    bool v = moon::Address::GetInterfaceAddresses(results);
    if (!v) {
        LOG_ERROR << "GetInterfaceAddresses failed";
        return;
    }
    for (auto& i : results) {
        LOG_INFO << i.first << " - " << i.second.first->toString() << " - " << i.second.second;
    }
}

void test_ipv4() {
    auto addr = moon::IPv4Address::Create("127.0.0.1");
    if (addr) {
        LOG_INFO << addr->toString();
    }
}

int main() {
    test_address();
    LOG_INFO << "---------------------------------";
    test_iface();
    LOG_INFO << "---------------------------------";
    test_ipv4();
    return 0;
}