#include <iostream>
#include <string>
#include "lcs.h"

int main() {
    std::string s1, s2;

    if (!(std::cin >> s1 >> s2)) {
        return 1;
    }

    std::cout << lcs_dp(s1, s2) << "\n";

    return 0;
}