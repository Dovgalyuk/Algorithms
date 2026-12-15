#ifndef LCS_H
#define LCS_H

#include <string>
#include <vector>

typedef std::vector<std::vector<int>> MemoTable;

int lcs_brute_force(const std::string& s1, const std::string& s2, int i, int j);
int lcs_dp(const std::string& s1, const std::string& s2);

#endif // LCS_H