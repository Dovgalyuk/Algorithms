#include "solver.h"

static const Int INT128_MAX = (Int(1) << 126);
static const Int INT128_MIN = -(Int(1) << 126);

static std::vector<std::vector<int>> bestKBrute;

static Int solveBruteRec(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r, bool wantMax) {
    if (l == r) return nums[l];

    Int best = wantMax ? INT128_MIN : INT128_MAX;
    int best_k = -1;

    for (int k = l; k < r; ++k) {
        Int lmin = solveBruteRec(nums, ops, l, k, false);
        Int lmax = solveBruteRec(nums, ops, l, k, true);
        Int rmin = solveBruteRec(nums, ops, k + 1, r, false);
        Int rmax = solveBruteRec(nums, ops, k + 1, r, true);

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
    if (wantMax) bestKBrute[l][r] = best_k;
    return best;
}

Int solveBrute(const std::vector<Int>& nums, const std::vector<char>& ops) {
    int n = (int)nums.size();
    bestKBrute.assign(n, std::vector<int>(n, -1));
    return solveBruteRec(nums, ops, 0, n - 1, true);
}

static std::string buildStringBrute(const std::vector<Int>& nums, const std::vector<char>& ops, int l, int r) {
    if (l == r) {
        std::string s;
        Int val = nums[l];
        if (val == 0) return "0";
        while (val > 0) { s += char('0' + val % 10); val /= 10; }
        std::string res;
        for (int i = (int)s.size() - 1; i >= 0; --i) res += s[i];
        return res;
    }

    int k = bestKBrute[l][r];
    if (k == -1) return "?";

    std::string left = buildStringBrute(nums, ops, l, k);
    std::string right = buildStringBrute(nums, ops, k + 1, r);
    return "(" + left + ops[k] + right + ")";
}

std::string getOptimalExpressionBrute(const std::vector<Int>& nums, const std::vector<char>& ops) {
    solveBrute(nums, ops);
    return buildStringBrute(nums, ops, 0, (int)nums.size() - 1);
}