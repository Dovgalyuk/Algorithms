#include "lcs.h"
#include <vector>
#include <algorithm>

typedef std::vector<std::vector<int>> MemoTable;

static int lcs_memoized(const std::string& s1, const std::string& s2,
    int i, int j, MemoTable& memo) {
    if (i == 0 || j == 0) return 0;
    if (memo[i][j] != -1) return memo[i][j];

    if (s1[i - 1] == s2[j - 1])
        memo[i][j] = 1 + lcs_memoized(s1, s2, i - 1, j - 1, memo);
    else
        memo[i][j] = std::max(lcs_memoized(s1, s2, i - 1, j, memo),
            lcs_memoized(s1, s2, i, j - 1, memo));
    return memo[i][j];
}

int lcs_dp(const std::string& s1, const std::string& s2) {
    int n = static_cast<int>(s1.size());
    int m = static_cast<int>(s2.size());
    MemoTable memo(n + 1, std::vector<int>(m + 1, -1));
    return lcs_memoized(s1, s2, n, m, memo);
}