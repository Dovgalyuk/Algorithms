#undef NDEBUG
#include "test_common.h"
#include <iostream>
#include <cassert>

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

void runTests(SolveFunc solve, ExprFunc getExpr, const std::string& algoName) {
    std::cout << "Testing " << algoName << "...\n";
    testCase("1+2-3*4", 0, solve, getExpr);
    testCase("5-3-10", 12, solve, getExpr);
    testCase("1-2-3", 2, solve, getExpr);
    testCase("1+2+3+4", 10, solve, getExpr);
    testCase("2*3-4+5", 8, solve, getExpr);
    testCase("0", 0, solve, getExpr);
    testCase("7", 7, solve, getExpr);
    testCase("10-20*3", -30, solve, getExpr);
    std::cout << algoName << " tests passed!\n";
}