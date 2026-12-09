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

int lcs_dp(const std::string& s1, const std::string& s2) {
    int n = s1.length();
    int m = s2.length();
    if (n == 0 || m == 0) return 0;

    std::vector<int> prev_row(m + 1, 0);
    std::vector<int> curr_row(m + 1, 0);

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (s1[i - 1] == s2[j - 1]) {
                curr_row[j] = prev_row[j - 1] + 1;
            }
            else {
                curr_row[j] = std::max(prev_row[j], curr_row[j - 1]);
            }
        }
        prev_row = curr_row;
    }
    return prev_row[m];
}