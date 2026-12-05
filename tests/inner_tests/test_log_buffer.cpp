#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

#include "logger/buffer.h"
#include "logger/buffer_config.h"
#include "moon/macros.h"

constexpr int RUNS = 7;
u64 g_target = 0;

std::atomic<u64> BENCHMARK_SINK{0};

u64 Observe(std::string_view value) noexcept {
    return static_cast<u64>(value.size())
         + static_cast<u8>(value.front())
         + static_cast<u8>(value[value.size() / 2])
         + static_cast<u8>(value.back());
}

u64 WriteWithSmallStreamBuffer(std::string_view message) {
    moon::detail::InlineBuffer<moon::detail::LOG_MESSAGE_INLINE_CAPACITY> buffer;
    moon::detail::SmallStreamBuffer<moon::detail::LOG_MESSAGE_INLINE_CAPACITY> stream_buffer(buffer);
    std::ostream stream(&stream_buffer);
    stream << message;
    return Observe(buffer.view());
}

u64 WriteWithStringStream(std::string_view message) {
    std::stringstream stream;
    stream << message;
    return Observe(stream.view());
}

template<typename Operator>
std::chrono::nanoseconds BenchmarkWrites(Operator&& operation) {
    u64 checksum = 0;
    const auto begin = std::chrono::steady_clock::now();
    for (u64 iter = 0; iter < g_target; ++iter) {
        checksum += operation();
    }
    const auto end = std::chrono::steady_clock::now();
    BENCHMARK_SINK.fetch_xor(checksum, std::memory_order_relaxed);
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
}

template<typename Benchmark>
double Run(Benchmark&& benchmark) {
    long double total_nanoseconds = 0.0L;
    for (int run = 0; run < RUNS; ++run) {
        total_nanoseconds += static_cast<long double>(benchmark().count());
    }
    return static_cast<double>(total_nanoseconds / RUNS);
}

void PrintResult(std::string_view name, double total_nanoseconds) {
    std::cout << std::left << std::setw(30) << name << std::right
              << total_nanoseconds << " ns \ttotal, "
              << total_nanoseconds / static_cast<double>(g_target) << " ns/op\n";
}

int main(int argc, char** argv) {
    if(argc != 2) {
        std::cerr << "Usage: ./test_log_buffer count\n";
        return 1;
    }
    g_target = std::stoull(argv[1]);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "operations: " << g_target << ", average of " << RUNS << " runs\n\n";
    constexpr std::array<std::size_t, 6> MESSAGE_SIZES = {50, 100, 200, 500, 1000, 2048};
    for (const std::size_t message_size : MESSAGE_SIZES) {
        const std::string message(message_size, 'x');
        const double small_stream_buffer_nanoseconds = Run([&](){
            return BenchmarkWrites([&](){ return WriteWithSmallStreamBuffer(message); });
        });
        const double stringsteam_nanoseconds = Run([&](){
            return BenchmarkWrites([&](){ return WriteWithStringStream(message); });
        });
        std::cout << "message: " << message_size << " characters" << std::endl;
        PrintResult("smallStreamBuffer", small_stream_buffer_nanoseconds);
        PrintResult("stringStream", stringsteam_nanoseconds);
        std::cout << "speedup: " << stringsteam_nanoseconds / small_stream_buffer_nanoseconds << "x\n\n";
    }
    return 0;
}
