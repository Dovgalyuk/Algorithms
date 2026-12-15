#include "solver_common.h"
#include <utility>

static std::vector<std::vector<std::array<Choice, 2>>> bestChoice;

static std::pair<Int, Int> solveRec(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r,
                                    std::vector<std::vector<std::pair<Int, Int>>>& dp,
                                    std::vector<std::vector<bool>>& used) {
    if (l == r) return {nums[l], nums[l]};
    if (used[l][r]) return dp[l][r];

    Int mn = INT128_MAX, mx = INT128_MIN;
    Choice minChoice, maxChoice;

    for (int k = l; k < r; ++k) {
        auto [lmin, lmax] = solveRec(nums, ops, l, k, dp, used);
        auto [rmin, rmax] = solveRec(nums, ops, k + 1, r, dp, used);

        Int lVals[2] = {lmin, lmax};
        Int rVals[2] = {rmin, rmax};

        for (int lm = 0; lm < 2; ++lm) {
            for (int rm = 0; rm < 2; ++rm) {
                Int v = applyOp(lVals[lm], rVals[rm], ops[k]);
                if (v < mn) {
                    mn = v;
                    minChoice = {k, lm == 1, rm == 1};
                }
                if (v > mx) {
                    mx = v;
                    maxChoice = {k, lm == 1, rm == 1};
                }
            }
        }
    }
    used[l][r] = true;
    dp[l][r] = {mn, mx};
    bestChoice[l][r][0] = minChoice;
    bestChoice[l][r][1] = maxChoice;
    return dp[l][r];
}

Int solve(const std::vector<Int>& nums, const std::vector<char>& ops) {
    int n = (int)nums.size();
    std::vector<std::vector<std::pair<Int, Int>>> dp(n, std::vector<std::pair<Int, Int>>(n));
    std::vector<std::vector<bool>> used(n, std::vector<bool>(n, false));
    bestChoice.assign(n, std::vector<std::array<Choice, 2>>(n));
    return solveRec(nums, ops, 0, n - 1, dp, used).second;
}

std::string getOptimalExpression(const std::vector<Int>& nums, const std::vector<char>& ops) {
    solve(nums, ops);
    return buildExpression(nums, ops, bestChoice, 0, (int)nums.size() - 1, true);
}

std::string algorithmName() { return "Dynamic Programming"; }