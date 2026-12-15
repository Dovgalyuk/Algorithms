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

int benchmark(size_t N, std::ofstream& results);

int main() {
    std::ofstream results("results.csv");

    if (!results.is_open()) {
        std::cout << "Invalid results file\n";
        return 1;
    }

    results << "N,BWA,Set,UnorderedSet\n";

    if (benchmark(10000, results) != 0) {
        return 1;
    }

    for (size_t N = 100000; N <= 1600000; N += 100000) {
        if (benchmark(N, results) != 0) {
            return 1;
        }

        std::cout << '\n';
    }

    results.close();

    if (results.fail()) {
        return 1;
    }

    return 0;
}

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

double testBWA(const Strings& data) {
    MySet set;

    auto start = Clock::now();
    for (size_t i = 0; i < data.size(); ++i) {
        if (!set.insert(data.get(i))) {
            std::cout << "Invalid insert el\n";
            return -1;
        }
    }
    auto end = Clock::now();

    if (set.size() != data.size()) {
        std::cout << "Invalid set size\n";
        return -1;
    }

    return std::chrono::duration<double>(end - start).count();
}

double testSet(const Strings& data) {
    std::set<std::string> set;

    auto start = Clock::now();
    for (size_t i = 0; i < data.size(); ++i) {
        if (!set.insert(data.get(i)).second) {
            std::cout << "Invalid insert el\n";
            return -1;
        }
    }
    auto end = Clock::now();

    return std::chrono::duration<double>(end - start).count();
}

double testUnorderedSet(const Strings& data) {
    std::unordered_set<std::string> set;

    auto start = Clock::now();
    for (size_t i = 0; i < data.size(); ++i) {
        if (!set.insert(data.get(i)).second) {
            std::cout << "Invalid insert el\n";
            return -1;
        }
    }
    auto end = Clock::now();

    return std::chrono::duration<double>(end - start).count();
}

int benchmark(size_t N, std::ofstream& results) {
    Generator generator;

    Strings generated = generator.generate(N);

    if (!generator.save("data.txt", generated)) {
        std::cout << "Invalid save file\n";
        return 1;
    }

    Strings data;

    if (!readFile("data.txt", data) || data.size() != N) {
        std::cout << "Invalid read file\n";
        return 1;
    }

    double bwaTime = testBWA(data);
    double setTime = testSet(data);
    double unorderedSetTime = testUnorderedSet(data);

    if (bwaTime < 0 || setTime < 0 || unorderedSetTime < 0) {
        return 1;
    }

    std::cout << "BWA (s): " << bwaTime << '\n';
    std::cout << "std::set (s): " << setTime << '\n';
    std::cout << "std::unordered_set (s): " << unorderedSetTime << '\n';

    results << N << ',' << bwaTime << ',' << setTime << ',' << unorderedSetTime << '\n';
    
    return 0;
}