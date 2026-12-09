#include <iostream>
#include <fstream>
#include <string>
#include <random>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <length> <output_file>\n";
        return 1;
    }

    int length = std::stoi(argv[1]);
    std::string filename = argv[2];

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis('a', 'z');

    std::ofstream out(filename);
    if (!out.is_open()) return 1;

    for (int i = 0; i < length; ++i) out << (char)dis(gen);
    out << "\n";
    for (int i = 0; i < length; ++i) out << (char)dis(gen);
    out << "\n";

    out.close();
    return 0;
}