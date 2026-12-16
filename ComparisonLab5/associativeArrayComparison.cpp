#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>
#include <chrono>
#include <string>
#include <vector>
#include "associativeArray.h"

int main() {
    std::ifstream input("../LibraryCPPTemplate/Tests/data.txt");

    if (!input) {
        std::cout << "File open error \n";
        return 1;
    }

    std::vector<PrefixTree::Item> items;
    PrefixTree::Item item;

    while (input >> item.key >> item.value) {
        items.push_back(item);
    }

    std::ofstream output("results.csv");

    if (!output) {
        std::cout << "Output file open error \n";
        return 1;
    }

    output << "Count,AssociativeArray,Map,UnorderedMap\n";

    size_t counts[] = {2500, 5000, 10000, 25000, 50000, 75000, 100000, 250000, 500000, 750000, 1000000};

    using Clock = std::chrono::steady_clock;

    for (size_t count : counts) {
        double array_time;
        double map_time;
        double unordered_map_time;

        {
            AssociativeArray array;

            auto start = Clock::now();
            for (size_t i = 0; i < count; i++) {
                array.insert(items[i].key, items[i].value);
            }
            auto end = Clock::now();

           array_time = std::chrono::duration<double>(end - start).count();
        }
        {
            std::map<std::string, std::string> map;
            auto start = Clock::now();
            for (size_t i = 0; i < count; i++) {
                map.insert({items[i].key, items[i].value});
            }
            auto end = Clock::now();

            map_time = std::chrono::duration<double>(end - start).count();
        }
        {
            std::unordered_map<std::string, std::string> unordered_map;

            auto start = Clock::now();
            for (size_t i = 0; i < count; i++) {
                unordered_map.insert({items[i].key, items[i].value});
            }
            auto end = Clock::now();

            unordered_map_time = std::chrono::duration<double>(end - start).count();
        }
        
        std::cout << "\n" << "Elements: " << count << "\n";
        std::cout << "AssociativeArray: " << array_time << " s\n";
        std::cout << "std::map: " << map_time << " s\n";
        std::cout << "std::unordered_map: " << unordered_map_time << " s\n";
        output << count << "," << array_time << "," << map_time << "," << unordered_map_time << "\n";
    }

    if (!output){
        std::cout << "File write error \n";
        return 1;
    }

    std::cout << "\n" << "Comparison completed \n";

    return 0;
}