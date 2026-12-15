#include <iostream>
#include <string>
#include "lcs.h"

int main() {
    std::string s1, s2;
    if (!(std::cin >> s1 >> s2)) {
        return 1;
    }

    std::cout << lcs_brute_force(s1, s2, s1.length(), s2.length()) << "\n";
    return 0;
}