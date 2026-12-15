#ifndef SOLVER_COMMON_H
#define SOLVER_COMMON_H

#include "solver.h"
#include <array>
#include <string>
#include <vector>

inline constexpr Int INT128_MAX = (Int(1) << 126);
inline constexpr Int INT128_MIN = -(Int(1) << 126);

struct Choice {
    int k = -1;
    bool leftMax = false;
    bool rightMax = false;
};

inline Int applyOp(Int a, Int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    return a * b;
}

std::string intToString(Int x);

std::string buildExpression(
    const std::vector<Int>& nums,
    const std::vector<char>& ops,
    const std::vector<std::vector<std::array<Choice, 2>>>& bestChoice,
    int l,
    int r,
    bool wantMax);

#endif