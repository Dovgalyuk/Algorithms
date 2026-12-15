#include <iostream>
#include <chrono>
#include <set>
#include <fstream>
#include <unordered_set>

#include "Set.h"
#include "generator.h"

typedef Set<std::string> MySet;
typedef std::chrono::steady_clock Clock;
typedef Vector<std::string> Strings;

bool readFile(const std::string& fileName, Strings& data) {
    std::ifstream file(fileName);

    if (!file.is_open()) return false;

    data.resize(0);

    std::string line;

    while (std::getline(file, line)) {
        data.set(data.size(), line);
    }

    return file.eof() && !file.bad();
}

double testBWA(const Strings& data);

// int main() {
//     
//
// }