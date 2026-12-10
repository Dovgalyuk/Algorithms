#include <iostream>
#include <vector>
#include "solver.h"
#include "bench_utils.h"

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    int max_n = std::stoi(argv[1]);
    int repeats = std::stoi(argv[2]);
    std::mt19937 rng(42);

    int brute_limit = std::min(max_n, 12);
    for (int n = 2; n <= brute_limit; ++n) {
        std::string expr = generateExpression(n, rng);
        std::vector<Int> nums;
        std::vector<char> ops;
        parseExpression(expr, nums, ops);

        double t_brute = 1e9;
        for (int r = 0; r < repeats; ++r) {
            t_brute = std::min(t_brute, measureMs([&]() { solve(nums, ops); }));
        }
        std::cout << n << "," << t_brute << "\n";
        std::cout.flush();
    }
    return 0;
}