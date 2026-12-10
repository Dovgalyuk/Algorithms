#include <iostream>
#include <vector>
#include "solver.h"
#include "bench_utils.h"

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    int max_n = std::stoi(argv[1]);
    int repeats = std::stoi(argv[2]);
    std::mt19937 rng(42);

    max_n = std::min(max_n, 25);
    for (int n = 2; n <= max_n; ++n) {
        std::string expr = generateExpression(n, rng);
        std::vector<Int> nums;
        std::vector<char> ops;
        parseExpression(expr, nums, ops);

        double t_dp = 1e9;
        for (int r = 0; r < repeats; ++r) {
            t_dp = std::min(t_dp, measureMs([&]() { solve(nums, ops); }));
        }
        std::cout << n << "," << t_dp << "\n";
        std::cout.flush();
    }
    return 0;
}