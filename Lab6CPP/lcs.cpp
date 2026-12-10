#include "lcs.h"
#include <vector>
#include <algorithm>

int lcs_brute_force(const std::string& s1, const std::string& s2, int i, int j) {
    if (i == 0 || j == 0) return 0;

    if (s1[i - 1] == s2[j - 1]) {
        return 1 + lcs_brute_force(s1, s2, i - 1, j - 1);
    }

    return std::max(
        lcs_brute_force(s1, s2, i - 1, j),
        lcs_brute_force(s1, s2, i, j - 1)
    );
}

int lcs_memoized_helper(const std::string& s1, const std::string& s2, int i, int j, std::vector<std::vector<int>>& memo) {
    if (i == 0 || j == 0) return 0;

    if (memo[i][j] != -1) return memo[i][j];

    if (s1[i - 1] == s2[j - 1]) {
        memo[i][j] = 1 + lcs_memoized_helper(s1, s2, i - 1, j - 1, memo);
    }
    else {
        memo[i][j] = std::max(
            lcs_memoized_helper(s1, s2, i - 1, j, memo),
            lcs_memoized_helper(s1, s2, i, j - 1, memo)
        );
    }
    return memo[i][j];
}

int lcs_dp(const std::string& s1, const std::string& s2) {
    int n = s1.length();
    int m = s2.length();
    std::vector<std::vector<int>> memo(n + 1, std::vector<int>(m + 1, -1));
    return lcs_memoized_helper(s1, s2, n, m, memo);
}