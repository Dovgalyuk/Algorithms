#ifndef ALGORITHMS_POSTFIXTREE_H
#define ALGORITHMS_POSTFIXTREE_H

#include <string>
#include "vector.h"

class PrefixTree {
private:
    struct Node {
        std::string prefix;
        std::string value;
        bool hasValue = false;
        Vector<Node*> children;
    };

    Node* root;

    Node* find_by_key(const std::string& key) {
        Node* current = root;
        std::string k = key;

        while (!k.empty()) {
            Node* child = nullptr;

            for (size_t i = 0; i < current->children.size(); i++) {
                Node* node = current->children.get(i);
                if (prefix(k, node->prefix) == node->prefix.size()) {
                    child = node;
                    break;
                }
            }

            if (child == nullptr) {
                return nullptr;
            }

            k = k.substr(child->prefix.size());
            current = child;
        }

        if (!current->hasValue) {
            return nullptr;
        }

        return current;
    }

public:
    PrefixTree();
    ~PrefixTree();

    size_t prefix(const std::string& first, const std::string& second) {
        size_t i = 0;

        while (i < first.size() && i < second.size() && first[i] == second[i]) {
            i++;
        }

        return i;
    }

    
};

#endif //ALGORITHMS_POSTFIXTREE_H
