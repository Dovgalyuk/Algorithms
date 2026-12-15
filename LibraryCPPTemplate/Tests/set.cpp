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

    return 0;
}