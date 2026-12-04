#include "splay_set.h"
#include <iostream>
#include <cstdlib>
#include <random>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std::chrono;

#define CHECK(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "CHECK FAILED: " << #condition << "\n" \
                      << "File: " << __FILE__ << ":" << __LINE__ << std::endl; \
            std::exit(1); \
        } \
    } while (0)

static void testBasic() {
    SplaySet c;
    CHECK(c.empty());
    c.insert("banana"); c.insert("apple"); c.insert("cherry");
    CHECK(c.size() == 3);
    CHECK(c.contains("apple") && c.contains("banana") && c.contains("cherry"));
    CHECK(!c.contains("date"));

    CHECK(c.erase("banana"));
    CHECK(!c.contains("banana"));
    CHECK(c.size() == 2);
    CHECK(!c.erase("missing"));

    std::vector<std::string> v;
    for (auto it = c.begin(); it != c.end(); ++it) v.push_back(*it);
    CHECK((v == std::vector<std::string>{"apple", "cherry"}));

    c.insert("apple");
    CHECK(c.size() == 2);

    c.clear();
    CHECK(c.empty() && c.begin() == c.end());
    std::cout << "[OK] Basic operations\n";
}

static void testIterationOrder() {
    SplaySet c;
    std::mt19937 rng(7);
    std::vector<std::string> ref;
    for (int i = 0; i < 20000; ++i) {
        std::string s(10, 'a');
        for (auto& ch : s) ch = 'a' + rng() % 26;
        c.insert(s); ref.push_back(s);
    }
    std::sort(ref.begin(), ref.end());
    ref.erase(std::unique(ref.begin(), ref.end()), ref.end());

    std::vector<std::string> got;
    for (auto it = c.begin(); it != c.end(); ++it) got.push_back(*it);
    CHECK(got == ref);
    std::cout << "[OK] Iteration order (" << ref.size() << " unique)\n";
}

static void testStress(size_t N) {
    std::mt19937 rng(42);
    std::vector<std::string> data;
    data.reserve(N);
    for (size_t i = 0; i < N; ++i) {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "key_%010zu", rng() % (N * 2));
        data.push_back(buf);
    }

    SplaySet c;
    auto t0 = steady_clock::now();
    for (auto& s : data) c.insert(s);
    auto t1 = steady_clock::now();
    for (auto& s : data) c.contains(s);
    auto t2 = steady_clock::now();
    for (size_t i = 0; i < N / 2; ++i) c.erase(data[i]);
    auto t3 = steady_clock::now();

    double ins = duration<double>(t1 - t0).count();
    double find = duration<double>(t2 - t1).count();
    double erase = duration<double>(t3 - t2).count();
    std::cout << "[STRESS N=" << N << "] insert=" << ins
        << "s find=" << find << "s erase=" << erase << "s\n";

    if (N >= 1000000)
        CHECK(ins < 180.0 && find < 180.0 && erase < 180.0);
}

int main() {
    testBasic();
    testIterationOrder();
    testStress(100000);
    testStress(1000000);
    std::cout << "All tests passed successfully!\n";
    return 0;
}