#undef NDEBUG
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include <random>
#include "solver.h"

using SolveFunc = Int(*)(const std::vector<Int>&, const std::vector<char>&);
using ExprFunc = std::string(*)(const std::vector<Int>&, const std::vector<char>&);

static void testCase(const std::string& s, Int expected, SolveFunc solve, ExprFunc getExpr) {
    std::vector<Int> nums;
    std::vector<char> ops;
    parseExpression(s, nums, ops);
    
    Int val = solve(nums, ops);
    assert(val == expected);
    
    std::string expr = getExpr(nums, ops);
    Int evalResult = evaluateExpression(expr);
    assert(evalResult == expected);
    
    std::cout << s << " -> " << expr << " = ";
    printInt(evalResult);
    std::cout << "\n";
}

int main(int argc, char** argv) {
    std::string algo = (argc > 1) ? argv[1] : "dp";
    SolveFunc solve;
    ExprFunc getExpr;

    if (algo == "brute") {
        solve = solveBrute;
        getExpr = getOptimalExpressionBrute;
        std::cout << "Testing Brute Force...\n";
    } else {
        solve = solveDP;
        getExpr = getOptimalExpression;
        std::cout << "Testing Dynamic Programming...\n";
    }

    testCase("1+2-3*4", 0, solve, getExpr);
    testCase("5-3-10", 12, solve, getExpr);
    testCase("1-2-3", 2, solve, getExpr);
    testCase("1+2+3+4", 10, solve, getExpr);
    testCase("2*3-4+5", 8, solve, getExpr);
    testCase("0", 0, solve, getExpr);
    testCase("7", 7, solve, getExpr);
    testCase("10-20*3", -30, solve, getExpr);

    if (algo != "brute") {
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
    }

    std::cout << "Tests passed!\n";
    return 0;
}