#include <iostream>
#include <string>
#include "Set.h"

typedef Set<std::string> MySet;

int main() {
    MySet set;
    const size_t N = 1000000;

    for (size_t i = 0; i < N; ++i) {
        if (!set.insert(std::to_string(i))) {
            std::cout << "Invalid insert el\n";
            return 1;
        }
    }
    
    if (set.size() != N) {
        std::cout << "Invalid set size\n";
        return 1;
    }

    for (size_t i = 0; i < N; ++i) {
        if (!set.find(std::to_string(i))) {
            std::cout << "Invalid search el\n";
            return 1;
        }
    }

    for (size_t i = N; i < 2 * N; ++i) {
        if (set.find(std::to_string(i))) {
            std::cout << "Invalid search el\n";
            return 1;
        }
    }

    for (size_t i = 0; i < N; ++i) {
        if (!set.remove(std::to_string(i))) {
            std::cout << "Invalid remove el\n";
            return 1;
        }
    }

    return 0;
}