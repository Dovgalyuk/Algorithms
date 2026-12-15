
#ifndef GENERATOR_TEMPLATE_H
#define GENERATOR_TEMPLATE_H
#include <string>
#include <random>
#include <utility>
#include <fstream>

#include "vector.h"

class Generator {
private:
    std::mt19937 random;
public:

    typedef Vector<std::string> Strings;

    Generator() : random(42) {};

    Strings generate(size_t n) {
        Strings data;
        data.resize(n);

        for (size_t i = 0; i < n; i++) {
            data.set(i, std::to_string(i));
        }

        for (size_t i = n; i > 1; --i) {
            std::uniform_int_distribution<size_t> distribution(0, i - 1);

            size_t j = distribution(random);

            std::swap(data.get(i - 1), data.get(j));
        }

        return data;
    }

    bool save(const std::string& fileName, const Strings& vector) {
        std::ofstream file(fileName);

        if (!file.is_open()) {
            return false;
        }

        for (size_t i = 0; i < vector.size(); i++) {
            file << vector.get(i) << '\n';
        }
        
        file.close();

        return !file.fail();
    }
};

#endif //GENERATOR_TEMPLATE_H
