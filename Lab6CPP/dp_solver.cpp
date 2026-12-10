#include "solver.h"
#include <utility>

static const Int INT128_MAX = (Int(1) << 126);
static const Int INT128_MIN = -(Int(1) << 126);

static std::vector<std::vector<int>> bestK;

static std::pair<Int, Int> solveRec(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r,
                                    std::vector<std::vector<std::pair<Int, Int>>>& dp,
                                    std::vector<std::vector<bool>>& used) {
    if (l == r) return {nums[l], nums[l]};
    if (used[l][r]) return dp[l][r];

    Int mn = INT128_MAX, mx = INT128_MIN;
    int best_k = -1;

    for (int k = l; k < r; ++k) {
        auto [lmin, lmax] = solveRec(nums, ops, l, k, dp, used);
        auto [rmin, rmax] = solveRec(nums, ops, k + 1, r, dp, used);

        for (Int a : {lmin, lmax}) {
            for (Int b : {rmin, rmax}) {
                Int v = 0;
                if (ops[k] == '+') v = a + b;
                else if (ops[k] == '-') v = a - b;
                else v = a * b;
                if (v < mn) mn = v;
                if (v > mx) { mx = v; best_k = k; }
            }
        }
    }
    used[l][r] = true;
    dp[l][r] = {mn, mx};
    bestK[l][r] = best_k;
    return dp[l][r];
}

Int solve(const std::vector<Int>& nums, const std::vector<char>& ops) {
    int n = (int)nums.size();
    std::vector<std::vector<std::pair<Int, Int>>> dp(n, std::vector<std::pair<Int, Int>>(n));
    std::vector<std::vector<bool>> used(n, std::vector<bool>(n, false));
    bestK.assign(n, std::vector<int>(n, -1));
    return solveRec(nums, ops, 0, n - 1, dp, used).second;
}

static std::string buildString(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r) {
    if (l == r) {
        std::string s;
        Int val = nums[l];
        if (val == 0) return "0";
        while (val > 0) { s += char('0' + val % 10); val /= 10; }
        std::string res;
        for (int i = (int)s.size() - 1; i >= 0; --i) res += s[i];
        return res;
    }
    int k = bestK[l][r];
    if (k == -1) return "?";
    return "(" + buildString(nums, ops, l, k) + ops[k] + buildString(nums, ops, k + 1, r) + ")";
}

std::string getOptimalExpression(const std::vector<Int>& nums, const std::vector<char>& ops) {
    solve(nums, ops);
    return buildString(nums, ops, 0, (int)nums.size() - 1);
}