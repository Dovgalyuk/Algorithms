#ifndef ALGORITHMS_ASSOCIATIVEARRAY_H
#define ALGORITHMS_ASSOCIATIVEARRAY_H
#include <string>

#include "prefixTree.h"
#include "vector.h"

class AssociativeArray {
public:
    struct Item {
        std::string key;
        std::string value;
    };
private:
    PrefixTree tree;

public:
};

#endif //ALGORITHMS_ASSOCIATIVEARRAY_H
