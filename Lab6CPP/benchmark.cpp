#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <random>
#include "lcs.h"

std::string generateRandomString(int length, std::mt19937& gen) {
    std::uniform_int_distribution<> dis('a', 'z');
    std::string result;
    for (int i = 0; i < length; ++i) result += (char)dis(gen);
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <output_csv>\n";
        return 1;
    }

    std::string test1 = "abcde";
    std::string test2 = "acbde";
    int expected = 4;
    if (lcs_dp(test1, test2) != expected || lcs_brute_force(test1, test2, 5, 5) != expected) {
        std::cerr << "ERROR: Unit test failed!\n";
        return 1;
    }
    std::cout << "Unit test passed! (abcde & acbde -> 4)\n\n";

    std::ofstream out(argv[1]);
    out << "N;BruteForce_Time_us;DP_Time_us\n";

    std::random_device rd;
    std::mt19937 gen(rd());

    std::cout << "Testing Brute Force...\n";
    for (int n = 5; n <= 17; n += 2) {
        std::string s1 = generateRandomString(n, gen);
        std::string s2 = generateRandomString(n, gen);

        auto start = std::chrono::high_resolution_clock::now();
        lcs_brute_force(s1, s2, n, n);
        auto end = std::chrono::high_resolution_clock::now();

        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        out << n << ";" << us << ";-1\n";
        std::cout << "N=" << n << ", Brute Force: " << us << " us\n";
    }

    std::cout << "Testing DP...\n";
    for (int n : {100, 500, 1000, 1500, 2000, 2500, 3000}) {
        std::string s1 = generateRandomString(n, gen);
        std::string s2 = generateRandomString(n, gen);

        auto start = std::chrono::high_resolution_clock::now();
        lcs_dp(s1, s2);
        auto end = std::chrono::high_resolution_clock::now();

        auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        out << n << ";-1;" << us << "\n";
        std::cout << "N=" << n << ", DP: " << us << " us\n";
    }

    out.close();
    std::cout << "Results saved to " << argv[1] << "\n";
    return 0;
}