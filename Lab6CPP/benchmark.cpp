#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>
#include <algorithm>
#include "solver.h"

template <typename Func>
static double measureMs(Func f) {
    auto start = std::chrono::high_resolution_clock::now();
    f();
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

static std::string generateExpression(int n, std::mt19937& rng) {
    const char ops[] = {'+', '-', '*'};
    std::string s;
    for (int i = 0; i < n; ++i) {
        s += std::to_string(rng() % 10);
        if (i < n - 1) s += ops[rng() % 3];
    }
    return s;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <max_n> <repeats>\n";
        return 1;
    }
    int max_n = std::stoi(argv[1]);
    int repeats = std::stoi(argv[2]);

    std::mt19937 rng(42);
    std::cout << "N,brute_ms,dp_ms\n";

    int brute_limit = std::min(max_n, 12);
    max_n = std::min(max_n, 25);

    for (int n = 2; n <= max_n; ++n) {
        std::string expr = generateExpression(n, rng);
        std::vector<Int> nums;
        std::vector<char> ops;
        parseExpression(expr, nums, ops);

        double t_brute = -1;
        if (n <= brute_limit) {
            t_brute = 1e9;
            for (int r = 0; r < repeats; ++r) {
                t_brute = std::min(t_brute, measureMs([&]() { solveBrute(nums, ops); }));
            }
        }

        double t_dp = 1e9;
        for (int r = 0; r < repeats; ++r) {
            t_dp = std::min(t_dp, measureMs([&]() { solveDP(nums, ops); }));
        }

        std::cout << n << "," << t_brute << "," << t_dp << "\n";
        std::cout.flush();
    }
    return 0;
}