#include "solver.h"

static const Int INT128_MAX = (Int(1) << 126);
static const Int INT128_MIN = -(Int(1) << 126);

static std::vector<std::vector<int>> bestK;

static Int solveRec(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r, bool wantMax) {
    if (l == r) return nums[l];
    Int best = wantMax ? INT128_MIN : INT128_MAX;
    int best_k = -1;

    for (int k = l; k < r; ++k) {
        Int lmin = solveRec(nums, ops, l, k, false);
        Int lmax = solveRec(nums, ops, l, k, true);
        Int rmin = solveRec(nums, ops, k + 1, r, false);
        Int rmax = solveRec(nums, ops, k + 1, r, true);

        for (Int a : {lmin, lmax}) {
            for (Int b : {rmin, rmax}) {
                Int v = 0;
                if (ops[k] == '+') v = a + b;
                else if (ops[k] == '-') v = a - b;
                else v = a * b;
                if (wantMax ? (v > best) : (v < best)) {
                    best = v;
                    best_k = k;
                }
            }
        }
    }
    if (wantMax) bestK[l][r] = best_k;
    return best;
}

Int solve(const std::vector<Int>& nums, const std::vector<char>& ops) {
    int n = (int)nums.size();
    bestK.assign(n, std::vector<int>(n, -1));
    return solveRec(nums, ops, 0, n - 1, true);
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