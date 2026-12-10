#ifndef BENCH_UTILS_H
#define BENCH_UTILS_H

#include <chrono>
#include <random>
#include <string>

template <typename Func>
double measureMs(Func f) {
    auto start = std::chrono::high_resolution_clock::now();
    f();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

inline std::string generateExpression(int n, std::mt19937& rng) {
    const char ops[] = {'+', '-', '*'};
    std::string s;
    for (int i = 0; i < n; ++i) {
        s += std::to_string(rng() % 10);
        if (i < n - 1) s += ops[rng() % 3];
    }
    return s;
}

#endif