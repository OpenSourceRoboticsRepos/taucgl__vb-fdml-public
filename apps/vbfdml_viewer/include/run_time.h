#pragma once

#include <chrono>
#include <string>
#include <utility>
#include <iostream>

#ifdef _WIN32
#define RUN_TIME(func, ...)                                                                                        \
    do {                                                                                                               \
        std::chrono::steady_clock::time_point start, end;                                                              \
        start = std::chrono::steady_clock::now();                                                                      \
        func(__VA_ARGS__);                                                                                                    \
        end = std::chrono::steady_clock::now();                                                                        \
        std::cout << "Done computing. Tike took: "                                                                     \
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000000.0 << "[sec]" \
                  << std::endl;                                                                                        \
    } while (0)
#else
#define RUN_TIME(func, args...)                                                                                        \
    do {                                                                                                               \
        std::chrono::steady_clock::time_point start, end;                                                              \
        start = std::chrono::steady_clock::now();                                                                      \
        func(args);                                                                                                    \
        end = std::chrono::steady_clock::now();                                                                        \
        std::cout << "Done computing. Tike took: "                                                                     \
                  << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000000.0 << "[sec]" \
                  << std::endl;                                                                                        \
    } while (0)
#endif