#include "splay_set.h"
#include <set>
#include <unordered_set>
#include <chrono>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std::chrono;

template <typename Func>
double measure(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto end = high_resolution_clock::now();
    return duration<double, std::milli>(end - start).count();
}

int main(int argc, char** argv) {
    std::string outPath = "benchmark_full.csv";
    std::vector<std::string> files;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--out" && i + 1 < argc) {
            outPath = argv[++i];
        }
        else {
            files.push_back(arg);
        }
    }

    if (files.empty()) {
        std::cerr << "Usage: " << argv[0] << " --out <file.csv> <data1.txt> [data2.txt...]\n";
        return 1;
    }

    std::ofstream fout(outPath);
    fout << "pattern,records,splay_ms,set_ms,unordered_set_ms\n";
    std::cout << "Pattern\tN\tSplay\tstd::set\tstd::unordered_set\n";

    for (const auto& file : files) {
        std::ifstream in(file);
        if (!in.is_open()) continue;
        std::string line;
        std::vector<std::string> data;

        while (std::getline(in, line)) {
            if (!line.empty()) data.push_back(line);
        }

        std::string pattern = "unknown";
        if (file.find("asc") != std::string::npos) pattern = "asc";
        else if (file.find("desc") != std::string::npos) pattern = "desc";
        else if (file.find("zigzag") != std::string::npos) pattern = "zigzag";
        else if (file.find("random") != std::string::npos) pattern = "random";

        for (size_t N : {1000, 5000, 10000, 25000, 50000, 100000, 250000, 500000, 1000000}) {
            if (N > data.size()) continue;

            double t_splay = measure([&]() {
                SplaySet c;
                for (size_t i = 0; i < N; ++i) c.insert(data[i]);
                });

            double t_set = measure([&]() {
                std::set<std::string> c;
                for (size_t i = 0; i < N; ++i) c.insert(data[i]);
                });

            double t_uset = measure([&]() {
                std::unordered_set<std::string> c;
                c.reserve(N);
                for (size_t i = 0; i < N; ++i) c.insert(data[i]);
                });

            std::cout << pattern << "\t" << N << "\t"
                << t_splay << "\t" << t_set << "\t" << t_uset << "\n";
            fout << pattern << "," << N << ","
                << t_splay << "," << t_set << "," << t_uset << "\n";
        }
    }
    std::cout << "Saved to " << outPath << "\n";
    return 0;
}