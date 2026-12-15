#include "solver_common.h"

static std::vector<std::vector<std::array<Choice, 2>>> bestChoice;

static Int solveRec(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r, bool wantMax) {
    if (l == r) return nums[l];
    Int best = wantMax ? INT128_MIN : INT128_MAX;
    Choice bestCh;

    for (int k = l; k < r; ++k) {
        Int lVals[2] = {
            solveRec(nums, ops, l, k, false),
            solveRec(nums, ops, l, k, true)
        };
        Int rVals[2] = {
            solveRec(nums, ops, k + 1, r, false),
            solveRec(nums, ops, k + 1, r, true)
        };

        for (int lm = 0; lm < 2; ++lm) {
            for (int rm = 0; rm < 2; ++rm) {
                Int v = applyOp(lVals[lm], rVals[rm], ops[k]);
                if (wantMax ? (v > best) : (v < best)) {
                    best = v;
                    bestCh = {k, lm == 1, rm == 1};
                }
            }
        }
    }
    bestChoice[l][r][wantMax ? 1 : 0] = bestCh;
    return best;
}

Int solve(const std::vector<Int>& nums, const std::vector<char>& ops) {
    int n = (int)nums.size();
    bestChoice.assign(n, std::vector<std::array<Choice, 2>>(n));
    return solveRec(nums, ops, 0, n - 1, true);
}

std::string getOptimalExpression(const std::vector<Int>& nums, const std::vector<char>& ops) {
    solve(nums, ops);
    return buildExpression(nums, ops, bestChoice, 0, (int)nums.size() - 1, true);
}

std::string algorithmName() { return "Brute Force"; }