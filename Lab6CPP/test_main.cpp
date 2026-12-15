#undef NDEBUG
#include <iostream>
#include <vector>
#include <cassert>
#include <string>
#include "solver.h"

static void testCase(const std::string& s, Int expected) {
    std::vector<Int> nums;
    std::vector<char> ops;
    parseExpression(s, nums, ops);
    
    Int val = solve(nums, ops);
    assert(val == expected);
    
    std::string expr = getOptimalExpression(nums, ops);
    assert(evaluateExpression(expr) == expected);
    
    std::cout << s << " -> " << expr << " = ";
    printInt(expected);
    std::cout << "\n";
}

int main() {
    std::cout << "Testing " << algorithmName() << "...\n";

    testCase("1+2-3*4", 0);
    testCase("5-3-10", 12);
    testCase("1-2-3", 2);
    testCase("1-2-3-4", 6);
    testCase("0-5*0-5", 25);
    testCase("1+2+3+4", 10);
    testCase("2*3-4+5", 8);
    testCase("0", 0);
    testCase("7", 7);
    testCase("10-20*3", -30);
    std::cout << "Tests passed!\n";
    return 0;
}