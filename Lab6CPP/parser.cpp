#undef NDEBUG
#include "solver.h"
#include "solver_common.h"
#include <iostream>
#include <cassert>

std::string intToString(Int x) {
    if (x == 0) return "0";
    bool neg = (x < 0);
    if (neg) x = -x;
    std::string s;
    while (x > 0) {
        s += char('0' + x % 10);
        x /= 10;
    }
    if (neg) s += '-';
    std::string res;
    res.reserve(s.size());
    for (int i = (int)s.size() - 1; i >= 0; --i) res += s[i];
    return res;
}

void printInt(Int x) {
    std::cout << intToString(x);
}

std::string buildExpression(
    const std::vector<Int>& nums,
    const std::vector<char>& ops,
    const std::vector<std::vector<std::array<Choice, 2>>>& bestChoice,
    int l,
    int r,
    bool wantMax) {
    if (l == r) return intToString(nums[l]);
    const Choice& ch = bestChoice[l][r][wantMax ? 1 : 0];
    if (ch.k == -1) return "?";
    return "(" + buildExpression(nums, ops, bestChoice, l, ch.k, ch.leftMax) +
           ops[ch.k] +
           buildExpression(nums, ops, bestChoice, ch.k + 1, r, ch.rightMax) + ")";
}

void parseExpression(const std::string& s, std::vector<Int>& nums, std::vector<char>& ops) {
    Int cur = 0;
    bool has_digit = false;
    for (char c : s) {
        if (c >= '0' && c <= '9') {
            cur = cur * 10 + (c - '0');
            has_digit = true;
        } else {
            if (has_digit) { nums.push_back(cur); cur = 0; has_digit = false; }
            if (c == '+' || c == '-' || c == '*') ops.push_back(c);
        }
    }
    if (has_digit) nums.push_back(cur);
}

static Int evaluateExpressionHelper(const std::string& s, int& pos);

static Int parseFactor(const std::string& s, int& pos) {
    if (s[pos] == '(') {
        pos++;
        Int val = evaluateExpressionHelper(s, pos);
        assert(s[pos] == ')');
        pos++;
        return val;
    }
    Int val = 0;
    while (pos < (int)s.size() && s[pos] >= '0' && s[pos] <= '9') {
        val = val * 10 + (s[pos] - '0');
        pos++;
    }
    return val;
}

static Int evaluateExpressionHelper(const std::string& s, int& pos) {
    Int left = parseFactor(s, pos);
    while (pos < (int)s.size() && (s[pos] == '+' || s[pos] == '-' || s[pos] == '*')) {
        char op = s[pos++];
        Int right = parseFactor(s, pos);
        if (op == '+') left += right;
        else if (op == '-') left -= right;
        else left *= right;
    }
    return left;
}

Int evaluateExpression(const std::string& s) {
    int pos = 0;
    return evaluateExpressionHelper(s, pos);
}