#undef NDEBUG
#include "test_common.h"
#include <random>
#include <cassert>
#include <iostream>

int main() {
    runTests(solveDP, getOptimalExpression, "Dynamic Programming");

    std::mt19937 rng(123);
    for (int n = 2; n <= 8; ++n) {
        for (int iter = 0; iter < 50; ++iter) {
            std::vector<Int> nums;
            std::vector<char> ops;
            std::string s;
            for (int i = 0; i < n; ++i) {
                s += std::to_string(rng() % 10);
                if (i < n - 1) {
                    const char ops_ch[] = {'+', '-', '*'};
                    s += ops_ch[rng() % 3];
                }
            }
            parseExpression(s, nums, ops);
            Int bf = solveBrute(nums, ops);
            Int dp = solveDP(nums, ops);
            assert(bf == dp);
        }
    }
    std::cout << "Stress test passed!\n";
    return 0;
}