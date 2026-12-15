#include <iostream>
#include <string>
#include "Set.h"

typedef Set<std::string> MySet;

int main() {
    MySet set;

    if (!set.empty() || set.size() != 0) {
        std::cout << "Set is not empty \n";
        return 1;
    }

    if (!set.insert("monkey") || set.size() != 1) {
        std::cout << "Invalid insert \n";
        return 1;
    }
    
    set.insert("banana");

    if (set.empty() || set.size() == 0) {
        std::cout << "Invalid insert \n";
        return 1;
    }

    if (set.size() != 2) {
        std::cout << "Invalid size \n";
        return 1;
    }

    set.insert("cat");
    set.insert("felix");

    if (set.size() != 4) {
        std::cout << "Invalid size \n";
        return 1;
    }

    size_t old_size = set.size();

    if (set.insert("monkey") || old_size != set.size()) {
        std::cout << "Invalid insert \n";
        return 1;
    }

    if (set.empty()) {
        std::cout << "Invalid empty method \n";
        return 1;
    }

    if (!set.find("banana") || !set.find("felix") || !set.find("monkey") || !set.find("cat")) {
        std::cout << "Invalid search \n";
        return 1;
    }

    old_size = set.size();

    if (!set.remove("monkey") || old_size - 1 != set.size()) {
        std::cout << "Invalid remove\n";
        return 1;
    }

    if (set.find("monkey")) {
        std::cout << "Invalid remove \n";
        return 1;
    }

    if (set.find("mouse")) {
        std::cout << "Invalid search \n";
        return 1;
    }

    old_size = set.size();

    if (set.remove("monkey") || old_size != set.size()) {
        std::cout << "Double remove \n";
        return 1;
    }

    if (!set.insert("monkey") || old_size + 1 != set.size()) {
        std::cout << "Invalid restore \n";
        return 1;
    }

    if (!set.find("monkey")) {
        std::cout << "Invalid restore and search \n";
        return 1;
    }

    if (!set.find("banana") || !set.find("felix") || !set.find("monkey") || !set.find("cat")) {
        std::cout << "Invalid search \n";
        return 1;
    }

    if (!set.remove("monkey") || !set.remove("cat")) {
        std::cout << "Invalid demote remove\n";
        return 1;
    }

    if (set.size() != 2) {
        std::cout << "Invalid demote size\n";
        return 1;
    }

    if (set.find("monkey") || set.find("cat") || !set.find("banana") || !set.find("felix")) {
        std::cout << "Invalid demote elements\n";
        return 1;
    }

    set.insert("dog");
    set.insert("mouse");
    set.insert("apple");
    set.insert("orange");

    if (!set.remove("dog") || !set.remove("mouse")) {
        std::cout << "Invalid demote merge remove\n";
        return 1;
    }

    if (set.size() != 4) {
        std::cout << "Invalid demote merge size\n";
        return 1;
    }

    if (set.find("dog") || set.find("mouse") || !set.find("apple") || !set.find("orange") || !set.find("banana") || !set.find("felix")) {
        std::cout << "Invalid demote merge elements\n";
        return 1;
    }

    set.insert("hedgehog");
    set.insert("fox");
    set.insert("bird");

    set.remove("banana");

    std::string expected[] = {"apple", "bird", "felix", "fox", "hedgehog", "orange"};

    size_t expected_size = sizeof(expected) / sizeof(expected[0]);

    auto it = set.iterator();
    size_t i = 0;

    while (it.hasNext()) {
        if (i >= expected_size) {
            std::cout << "Index out of range\n";
            return 1;
        }

        if (it.next() == expected[i]) {
            i++;
            continue;
        }

        std::cout << "not same\n";
        return 1;
    }

    if (i != expected_size) {
        std::cout << "Invalid iterator size\n";
        return 1;
    }

    for (size_t ind = 0; ind < expected_size; ind++) {
        if (!set.remove(expected[ind])) {
            std::cout << "invalid remove element";
            return 1;
        }
    }

    if (!set.empty() || set.size() != 0) {
        std::cout << "Invalid empty set\n";
        return 1;
    }

    if (set.iterator().hasNext()) {
        std::cout << "Invalid empty iterator\n";
        return 1;
    }

    return 0;
}