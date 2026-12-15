#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <algorithm>

int main(int argc, char* argv[]) {

    if (argc != 3) {
        std::cout << "Incorrenct usage";
        return 1;
    }

    size_t size = std::stoi(argv[1]);
    std::ofstream output(argv[2]);

    if (!output) {
        std::cout << "Output open error";
        return 1;
    }

    std::vector<size_t> numbers(size);

    for (size_t i = 0; i < size; i++) {
        numbers[i] = i;
    }

    std::mt19937 generator(42);

    std::shuffle(numbers.begin(), numbers.end(), generator);

    for (size_t i = 0; i < size; i++) {
        output << numbers[i] << " " << numbers[i] << '\n';
    }

    if (!output) {
        std::cout << "File write error";
        return 1;
    }

    return 0;
}
