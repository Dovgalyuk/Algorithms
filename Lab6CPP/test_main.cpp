#undef NDEBUG
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <random>
#include "solver.h"

#ifdef TEST_BRUTE
    #define ALGO_NAME "Brute Force"
    #define SOLVE_FUNC solveBrute
    #define EXPR_FUNC getOptimalExpressionBrute
#else
    #define ALGO_NAME "Dynamic Programming"
    #define SOLVE_FUNC solveDP
    #define EXPR_FUNC getOptimalExpression
#endif

static void testCase(const std::string& s, Int expected) {
    std::vector<Int> nums;
    std::vector<char> ops;
    parseExpression(s, nums, ops);
    Int val = SOLVE_FUNC(nums, ops);
    assert(val == expected);
    
    std::string expr = EXPR_FUNC(nums, ops);
    Int evalResult = evaluateExpression(expr);
    assert(evalResult == expected);
    
    std::cout << s << " -> " << expr << " = ";
    printInt(evalResult);
    std::cout << "\n";
}

int main() {
    std::cout << "Testing " << ALGO_NAME << "...\n";

    testCase("1+2-3*4", 0);
    testCase("5-3-10", 12);
    testCase("1-2-3", 2);
    testCase("1+2+3+4", 10);
    testCase("2*3-4+5", 8);
    testCase("0", 0);
    testCase("7", 7);
    testCase("10-20*3", -30);

#ifndef TEST_BRUTE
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
#endif

    std::cout << ALGO_NAME << " tests passed!\n";
    return 0;
}