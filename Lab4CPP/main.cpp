#include <fstream>
#include <iostream>
#include "Pfirsich.h"

int main(int argc, char* argv[]) {
    if (argc > 1) {
        std::ifstream f(argv[1]);
        if (!f) {
            std::cerr << "Failed to open input file: " << argv[1] << "\n";
            return 1;
        }
        return runKruskal(f, std::cout);
    }
    return runKruskal(std::cin, std::cout);
}