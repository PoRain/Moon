#include "moon/utils/thread_utils.h"
#include <thread>
#include <string>
#include <iostream>
#include <unistd.h>

#if defined (__linux__)
#include <pthread.h>
#endif

int main() {
    std::cout << "1: main thread id: " << moon::GetThreadId() << std::endl;

    std::cout << "2: main thread name: " << moon::GetThreadName() << std::endl;

    sleep(30); // top -H -p <pid>
    moon::SetThreadName("main_thread");
    std::cout << "3: main thread name: " << moon::GetThreadName() << std::endl;
    sleep(10);
    moon::SetThreadName("月霜凝竹影");
    std::cout << "4: main thread name: " << moon::GetThreadName() << std::endl;
    sleep(10);
    moon::SetThreadName("月霜凝竹影月霜凝竹影月霜凝竹影月霜凝竹影月霜凝竹影");
    std::cout << "5: main thread name: " << moon::GetThreadName() << std::endl;
    sleep(10);
    std::thread worker([](){
        std::cout << "6: son thread id: " << moon::GetThreadId() << std::endl;
        std::cout << "7: son thread name: " << moon::GetThreadName() << std::endl;
        sleep(10);
        moon::SetThreadName("son-thread-long-name");
        std::cout << "8: son thread name: " << moon::GetThreadName() << std::endl;
        sleep(10);
        moon::SetThreadName("");
        std::cout << "9: son thread name: " << moon::GetThreadName() << std::endl;
    });
    worker.join();
}