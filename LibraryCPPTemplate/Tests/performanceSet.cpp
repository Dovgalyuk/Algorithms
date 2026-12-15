#include <iostream>
#include <string>
#include <chrono>

#include "Set.h"
#include "vector.h"
#include "generator.h"

typedef Set<std::string> MySet;
typedef std::chrono::steady_clock Clock;

int performanceTest(size_t N);

int main() {
    for (size_t N = 62500; N <= 1000000; N *= 2) {
        if (performanceTest(N) != 0) {
            return 1;
        }

        std::cout << '\n';
    }

    return 0;
}

int performanceTest(size_t N) {
    MySet set;
    Generator generator;

    Vector<std::string> data = generator.generate(N);

    auto start = Clock::now();
    for (size_t i = 0; i < N; ++i) {
        if (!set.insert(data.get(i))) {
            std::cout << "Invalid insert el\n";
            return 1;
        }
    }
    auto end = Clock::now();

    auto duration = std::chrono::duration<double>(end - start);

    std::cout << "insert time (s): " << duration.count() << '\n';

    if (set.size() != N) {
        std::cout << "Invalid set size\n";
        return 1;
    }

    start = Clock::now();
    for (size_t i = 0; i < N; ++i) {
        if (!set.find(data.get(i))) {
            std::cout << "Invalid search el\n";
            return 1;
        }
    }
    end = Clock::now();

    duration = std::chrono::duration<double>(end - start);

    std::cout << "search time (s): " << duration.count() << '\n';
    
    Generator::Strings invalidData;
    invalidData.resize(N);

    for (size_t i = 0; i < N; ++i) {
        invalidData.set(i, std::to_string(N + i));
    }

    start = Clock::now();
    for (size_t i = 0; i < N; ++i) {
        if (set.find(invalidData.get(i))) {
            std::cout << "Invalid search el\n";
            return 1;
        }
    }
    end = Clock::now();

    duration = std::chrono::duration<double>(end - start);

    std::cout << "search of inv time (s): " << duration.count() << '\n';


    start = Clock::now();
    for (size_t i = 0; i < N; ++i) {
        if (!set.remove(data.get(i))) {
            std::cout << "Invalid remove el\n";
            return 1;
        }
    }
    end = Clock::now();

    duration = std::chrono::duration<double>(end - start);

    std::cout << "remove time (s): " << duration.count() << '\n';

    if (!set.empty() || set.size() != 0) {
        std::cout << "Invalid empty set\n";
        return 1;
    }

    return 0;
}