#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

int main(int argc, char** argv) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " <file> <count> <asc|desc|rand|random|zigzag>\n";
        return 1;
    }
    std::string filename = argv[1];
    size_t count = std::stoull(argv[2]);
    std::string mode = argv[3];

    std::vector<std::string> data;
    data.reserve(count);

    for (size_t i = 0; i < count; ++i) {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "key_%010zu", i);
        data.push_back(buf);
    }

    std::mt19937 rng(2024);
    if (mode == "rand" || mode == "random") {
        std::shuffle(data.begin(), data.end(), rng);
    }
    else if (mode == "desc") {
        std::reverse(data.begin(), data.end());
    }
    else if (mode == "zigzag") {
        std::vector<std::string> z;
        z.reserve(count);
        size_t l = 0, r = count - 1;
        for (size_t i = 0; i < count; ++i) {
            z.push_back((i % 2 == 0) ? data[l++] : data[r--]);
        }
        data = z;
    }

    std::ofstream out(filename);
    if (!out) return 1;
    for (const auto& s : data) {
        out << s << "\n";
    }
    return 0;
}