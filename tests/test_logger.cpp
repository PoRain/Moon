#include "moon/logger/appender.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string_view>
#include <moon/logger/log.h>

int main() {
    const std::filesystem::path output_path = std::filesystem::temp_directory_path() / "test_logger.log";
    std::ofstream f(output_path, std::ios::binary | std::ios::trunc);

    auto logger = std::make_shared<moon::Logger>("test");
    logger->addAppender(moon::MakeStdoutAppender());
    logger->addAppender(moon::MakeFileAppender(output_path.string()));

    MOON_LOG_DEBUG(logger) << "debug message";
    MOON_LOG_INFO(logger) << "info message";
    MOON_LOG_WARN(logger) << "warn message";
    MOON_LOG_ERROR(logger) << "error message";
    MOON_LOG_FATAL(logger) << "fatal message";
    std::cout << "============================================\n";
    MOON_LOG_FMT_DEBUG(logger, "debug message");
    MOON_LOG_FMT_INFO(logger, "info message");
    MOON_LOG_FMT_WARN(logger, "warn message");
    MOON_LOG_FMT_ERROR(logger, "error message");
    MOON_LOG_FMT_FATAL(logger, "fatal message");

    char c = 'a';
    int i = 42;
    const char msg1[] = "hello";
    const std::string msg2 = "world";
    const std::string_view msg3 = "MOON 磐石";

    auto g_logger = logger;
    std::cout << "============================================\n";
    LOG_INFO << "c=" << c << " i=" << i << " msg1: " << msg1 << " msg2: " << msg2 << " msg3: " << msg3;
    MOON_LOG_FMT_INFO(logger, "c=%c i=%d msg1: %s msg2: %s msg3: %s", c, i, msg1, msg2.c_str(), msg3.data());
    LOG_FMT_INFO("c=%c i=%d msg1: %s msg2: %s msg3: %s", c, i, msg1, msg2.c_str(), msg3.data());
    LOG_DEBUG << "abc";

    logger->sync();
    std::cout << "\nThe same records were written to: " << output_path << '\n';
    return 0;
    

}