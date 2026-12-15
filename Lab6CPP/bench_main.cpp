#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "solver.h"
#include "bench_utils.h"

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    int max_n = std::stoi(argv[1]);
    int repeats = std::stoi(argv[2]);
    std::mt19937 rng(42);

    for (int n = 2; n <= max_n; ++n) {
        std::string expr = generateExpression(n, rng);
        std::vector<Int> nums;
        std::vector<char> ops;
        parseExpression(expr, nums, ops);

        double t = 1e9;
        for (int r = 0; r < repeats; ++r) {
            t = std::min(t, measureMs([&]() { solve(nums, ops); }));
        }
        std::cout << n << "," << t << "\n";
        std::cout.flush();
    }
    return 0;
}