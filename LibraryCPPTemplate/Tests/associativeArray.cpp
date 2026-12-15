#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include "associativeArray.h"

int main()
{
    AssociativeArray array;

    if (array.find("car") != nullptr)
    {
        std::cout << "Empty array search error \n";
        return 1;
    }

    if (array.remove("car"))
    {
        std::cout << "Empty array remove error \n";
        return 1;
    }

    if (array.iterator().hasNext())
    {
        std::cout << "Empty iterator error \n";
        return 1;
    }

    array.insert("car", "1");
    array.insert("cat", "2");
    array.insert("cart", "3");
    array.insert("dog", "4");
    array.insert("book", "5");

    if (array.find("car") == nullptr ||
        array.find("cat") == nullptr ||
        array.find("cart") == nullptr ||
        array.find("dog") == nullptr ||
        array.find("book") == nullptr)
    {
        std::cout << "Insertion error \n";
        return 1;
    }

    if (*array.find("car") != "1" ||
        *array.find("cat") != "2" ||
        *array.find("cart") != "3" ||
        *array.find("dog") != "4" ||
        *array.find("book") != "5")
    {
        std::cout << "Value error \n";
        return 1;
    }

    if (array.find("ca") != nullptr ||
        array.find("do") != nullptr ||
        array.find("bird") != nullptr ||
        array.find("cars") != nullptr)
    {
        std::cout << "Invalid key search error \n";
        return 1;
    }

    array.insert("car", "100");

    if (array.find("car") == nullptr ||
        *array.find("car") != "100")
    {
        std::cout << "Value error \n";
        return 1;
    }

    PrefixTree::Iterator it = array.iterator();

    std::string expected_keys[] = {
        "book", "car", "cart", "cat", "dog"
    };

    std::string expected_values[] = {
        "5", "100", "3", "2", "4"
    };

    size_t count = 0;

    while (it.hasNext())
    {
        PrefixTree::Item item = it.next();

        if (count >= 5 || item.key != expected_keys[count] || item.value != expected_values[count])
        {
            std::cout << "Iterator error \n";
            return 1;
        }

        std::cout << item.key << " " << item.value << "\n";

        count++;
    }

    if (count != 5) {
        std::cout << "Iterator count error\n";
        return 1;
    }

    if (!array.remove("car") || array.find("car") != nullptr) {
        std::cout << "Key remove error\n";
        return 1;
    }

    if (array.find("cart") == nullptr || *array.find("cart") != "3") {
        std::cout << "Child preservation error\n";
        return 1;
    }

    if (array.remove("car")) {
        std::cout << "Duplicate remove error \n";
        return 1;
    }

    if (!array.remove("cat")) {
        std::cout << "Node remove error \n";
        return 1;
    }

    if (array.find("cat") != nullptr ||
        array.find("cart") == nullptr ||
        *array.find("cart") != "3") {
        std::cout << "Node join error \n";
        return 1;
    }

    array.insert("ca", "6");

    if (array.find("ca") == nullptr ||
        *array.find("ca") != "6" ||
        array.find("cart") == nullptr ||
        *array.find("cart") != "3") {
        std::cout << "Split error \n";
        return 1;
    }

    array.insert("", "empty key");

    if (array.find("") == nullptr ||
        *array.find("") != "empty key") {
        std::cout << "Empty key insertion error \n";
        return 1;
    }

    PrefixTree::Iterator root_it = array.iterator();

    if (!root_it.hasNext()) {
        std::cout << "Root iterator error\n";
        return 1;
    }

    PrefixTree::Item root_item = root_it.next();

    if (root_item.key != "" || root_item.value != "empty key") {
        std::cout << "Empty key iterator error \n";
        return 1;
    }

    if (!array.remove("") || array.find("") != nullptr) {
        std::cout << "Empty key remove error \n";
        return 1;
    }

    array.insert("empty", "");

    if (array.find("empty") == nullptr || *array.find("empty") != "") {
        std::cout << "Empty value error \n";
        return 1;
    }

    if (!array.remove("empty") ||
        !array.remove("ca") ||
        !array.remove("cart") ||
        !array.remove("dog") ||
        !array.remove("book")) {
        std::cout << "Array clear error \n";
        return 1;
    }

    if (array.iterator().hasNext()) {
        std::cout << "Iterator after remove error \n";
        return 1;
    }

    array.insert("new", "10");

    if (array.find("new") == nullptr || *array.find("new") != "10") {
        std::cout << "Reinsert error \n";
        return 1;
    }

    std::cout << "All methods tests passed\n";

    std::ifstream input("data.txt");

    if (!input) {
        std::cout << "File opening error \n";
        return 1;
    }

    std::vector<PrefixTree::Item> items;

    PrefixTree::Item item;

    while (input >> item.key >> item.value) {
        items.push_back(item);
    }

    if (items.size() < 1000000) {
        std::cout << "Invalid input sizem\n";
        return 1;
    }

    size_t counts[] = {10000, 100000, 1000000};

    using Clock = std::chrono::steady_clock;

    double previous_insert_time = 0;
    double previous_find_time = 0;
    double previous_remove_time = 0;

    for (size_t size : counts)
    {
        AssociativeArray load_array;

        std::cout << '\n' << "Elements: " << size << '\n';

        auto start = Clock::now();

        for (size_t i = 0; i < size; i++) {
            load_array.insert(items[i].key, items[i].value);
        }

        auto end = Clock::now();

        double insert_time = std::chrono::duration<double>(end - start).count();

        std::cout << "Insertion time: " << insert_time << " s\n";

        start = Clock::now();

        for (size_t i = 0; i < size; i++) {
            const std::string* value = load_array.find(items[i].key);

            if (value == nullptr || *value != items[i].value) {
                std::cout << "Load search error \n";
                return 1;
            }
        }

        end = Clock::now();

        double find_time = std::chrono::duration<double>(end - start).count();

        std::cout << "Search time: " << find_time << " s\n";

        start = Clock::now();

        for (size_t i = 0; i < size; i++) {
            if (!load_array.remove(items[i].key)) {
                std::cout << "Load remove error \n";
                return 1;
            }
        }

        end = Clock::now();

        double remove_time = std::chrono::duration<double>(end - start).count();

        std::cout << "Remove time: " << remove_time << " s\n";

        for (size_t i = 0; i < size; i++) {
            if (load_array.find(items[i].key) != nullptr) {
                std::cout << "Removed key search error \n";
                return 1;
            }
        }

        if (load_array.iterator().hasNext()) {
            std::cout << "Load array clear error \n";
            return 1;
        }

        if (previous_insert_time > 0 && previous_find_time > 0 &&
            previous_remove_time > 0) {
            std::cout << "Insertion time growth: " << insert_time / previous_insert_time << "\n";

            std::cout << "Search time growth: " << find_time / previous_find_time << "\n";

            std::cout << "Remove time growth: " << remove_time / previous_remove_time << "\n";
        }

        previous_insert_time = insert_time;
        previous_find_time = find_time;
        previous_remove_time = remove_time;
    }

    std::cout << "All load tests passed \n";
    std::cout << "All associative array tests passed \n";

    return 0;
}