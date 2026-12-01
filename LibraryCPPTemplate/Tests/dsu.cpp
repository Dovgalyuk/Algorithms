#include <iostream>
#include "dsu.h"

int main() {
    DSU dsu(5);

    for (size_t i = 0; i < 5; i++) {
        if (dsu.find(i) != i) {
            std::cout << "dsu_find error\n";
            return 1;
        }
    }

    if (!dsu.unite(0, 1)) {
        std::cout << "dsu_unite error\n";
        return 1;
    }

    if (dsu.find(0) != dsu.find(1)) {
        std::cout << "dsu_find error\n";
        return 1;
    }

    if (dsu.find(0) == dsu.find(2)) {
        std::cout << "dsu_find error\n";
        return 1;
    }

    if (!dsu.unite(2, 3)) {
        std::cout << "dsu_unite error\n";
        return 1;
    }

    if (!dsu.unite(1, 2)) {
        std::cout << "dsu_unite error\n";
        return 1;
    }

    for (size_t i = 0; i < 4; i++) {
        if (dsu.find(i) != dsu.find(0)) {
            std::cout << "dsu_find error\n";
            return 1;
        }
    }

    if (dsu.unite(0, 3) || dsu.unite(0, 0)) {
        std::cout << "dsu_unite error\n";
        return 1;
    }

    if (dsu.find(4) != 4) {
        std::cout << "dsu_find error\n";
        return 1;
    }

    std::cout << "DSU: ";
    for (size_t i = 0; i < 5; i++) {
        std::cout << dsu.find(i) << " ";
    }
    std::cout << "\n";

    return 0;
}
