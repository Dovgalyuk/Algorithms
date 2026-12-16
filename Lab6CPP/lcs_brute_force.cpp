#include "lcs.h"
#include <algorithm>

int lcs_brute_force(const std::string& s1, const std::string& s2, int i, int j) {
    if (i == 0 || j == 0) return 0;
    if (s1[i - 1] == s2[j - 1])
        return 1 + lcs_brute_force(s1, s2, i - 1, j - 1);
    return std::max(lcs_brute_force(s1, s2, i - 1, j),
        lcs_brute_force(s1, s2, i, j - 1));
}