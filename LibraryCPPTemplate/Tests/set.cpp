#include <iostream>
#include <string>
#include "Set.h"

typedef Set<std::string> MySet;

int main() {
    MySet set;

    if (!set.empty() || set.size() != 0) {
        std::cout << "Set is not empty \n";
        return 1;
    }
}