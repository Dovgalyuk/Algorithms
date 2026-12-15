#ifndef ALGORITHMS_ASSOCIATIVEARRAY_H
#define ALGORITHMS_ASSOCIATIVEARRAY_H
#include <string>

#include "prefixTree.h"

class AssociativeArray {
private:
    PrefixTree tree;

public:
    void insert(const std::string& key, const std::string& value) {
        tree.insert(key, value);
    }

    const std::string* find(const std::string& key) const{
        return tree.find(key);
    }

    bool remove(const std::string& key) {
        return tree.remove(key);
    }

    PrefixTree::Iterator iterator() const{
        return tree.iterator();
    }
};

#endif //ALGORITHMS_ASSOCIATIVEARRAY_H
