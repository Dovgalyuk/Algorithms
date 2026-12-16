#include "lcs.h"

int lcs(const std::string& s1, const std::string& s2) {
    return lcs_brute_force(s1, s2, static_cast<int>(s1.size()), static_cast<int>(s2.size()));
}