#ifndef ALGORITHMS_PREFIXTREE_H
#define ALGORITHMS_PREFIXTREE_H

#include <string>
#include "vector.h"

class PrefixTree {
private:
    struct Node;

    using VectorNode = Vector<Node*>;

    struct Node {
        std::string prefix;
        std::string value;
        bool hasValue = false;
        VectorNode children;
    };

    Node* root;

    static size_t prefix(const std::string& first, const std::string& second) {
        size_t i = 0;

        while (i < first.size() && i < second.size() && first[i] == second[i]) {
            i++;
        }

        return i;
    }

    void split(Node* node, size_t len) {
        Node* child = new Node;

        child->prefix = node->prefix.substr(len);
        child->value = node->value;
        child->hasValue = node->hasValue;
        child->children = node->children;

        node->prefix = node->prefix.substr(0, len);
        node->value.clear();
        node->hasValue = false;

        node->children.resize(1);
        node->children.set(0, child);
    }

    void join(Node* node) {
        if (node == root || node->hasValue || node->children.size() != 1) {
            return;
        }

        Node* child = node->children.get(0);
        node->prefix = node->prefix + child->prefix;
        node->value = child->value;
        node->hasValue = child->hasValue;
        node->children = child->children;

        delete child;
    }

    size_t find_index(const VectorNode& children, char first_char) const{
        size_t left = 0;
        size_t right = children.size();

        while (left < right) {
            size_t middle = left + (right - left) / 2;
            if (children.get(middle)->prefix[0] < first_char) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        return left;
    }

    void insert_child(Node* parent, Node* child, size_t index) {
        VectorNode& children = parent->children;

        size_t size = children.size();
        children.resize(size + 1);

        for (size_t i = size; i > index; i--) {
            children.set(i, children.get(i - 1));
        }

        children.set(index, child);
    }

    void remove_child(Node* parent, size_t index) {
        VectorNode& children = parent->children;
        Node* child = children.get(index);

        for (size_t i = index; i + 1 < children.size(); i++) {
            children.set(i, children.get(i + 1));
        }

        children.resize(children.size() - 1);

        delete child;
    }

    bool remove_recursive(Node* node, const std::string& key) {
        if (key.empty()) {
            if (!node->hasValue) {
                return false;
            }

            node->value.clear();
            node->hasValue = false;

            return true;
        }

        size_t index_child = find_index(node->children, key[0]);
        Node* child = nullptr;

        if (index_child < node->children.size()) {
            Node* candidate = node->children.get(index_child);
            if (candidate->prefix[0] == key[0]) {
                child = candidate;
            }
        }

        if (child == nullptr) {
            return false;
        }

        size_t size = prefix(key, child->prefix);
        if (size == child->prefix.size()) {
            bool removed = remove_recursive(child, key.substr(size));

            if (!removed) {
                return false;
            }

            if (!child->hasValue) {
                if (child->children.size() == 0){
                    remove_child(node, index_child);
                } else if (child->children.size() == 1){
                    join(child);
                }
            }
            return removed;
        }

        return false;
    }

    void destroy(Node* node) {
        for (size_t i = 0; i < node->children.size(); i++) {
            destroy(node->children.get(i));
        }

        delete node;
    }

public:
    PrefixTree() {
        root = new Node;
    }

    ~PrefixTree() {
        destroy(root);
    }

    struct Item {
        std::string key;
        std::string value;
    };

    void insert(const std::string& key, const std::string& value) {
        Node* current = root;
        std::string k = key;
        
        while (!k.empty()) {
            size_t index_child = find_index(current->children, k[0]);
            Node* child = nullptr;
            size_t len = 0;

            if (index_child < current->children.size()) {
                Node* candidate = current->children.get(index_child);
                if (candidate->prefix[0] == k[0]) {
                    child = candidate;
                    len = prefix(child->prefix, k);
                }
            }

            if (child == nullptr) {
                child = new Node;
                child->prefix = k;
                child->value = value;
                child->hasValue = true;

                insert_child(current, child, index_child);

                return;
            }

            if(len < child->prefix.size()) {
                split(child, len);
            }

            current = child;
            k = k.substr(len);
        }
        current->value = value;
        current->hasValue = true;
    }

    const std::string* find(const std::string& key) const{
        Node* current = root;
        std::string k = key;

        while (!k.empty()) {
            size_t index_child = find_index(current->children, k[0]);
            Node* child = nullptr;

            if (index_child < current->children.size()) {
                Node* candidate = current->children.get(index_child);
                if (prefix(k, candidate->prefix) == candidate->prefix.size()) {
                    child = candidate;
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

        return &current->value;
    }

    bool remove(const std::string& key) {
        return remove_recursive(root, key);
    }

    struct Iterator {
    private:
        struct State {
            Node* node = nullptr;
            std::string key;
        };

        Vector<State> stack;
        State current;

        void find_next() {
            current = State{};

            while (stack.size() > 0) {
                State state = stack.get(stack.size() - 1);
                stack.resize(stack.size() - 1);

                for (size_t i = state.node->children.size(); i > 0; i--) {
                    Node* child = state.node->children.get(i-1);

                    size_t index = stack.size();
                    stack.resize(index + 1);

                    stack.set(index, State{child, state.key + child->prefix});
                }

                if (state.node->hasValue) {
                    current = state;
                    return;
                }
            }
        }

    public:
        Iterator(Node* node = nullptr) {
            if (node != nullptr) {
                stack.resize(1);
                stack.set(0, State{node, node->prefix});
            }

            find_next();
        }

        bool hasNext() {
            return current.node != nullptr;
        }

        Item next() {
            if (!hasNext()) {
                return Item();
            }

            Item item{current.key, current.node->value};

            find_next();

            return item;
        }
    };

    Iterator iterator() const {
        return Iterator(root);
    }
};

#endif //ALGORITHMS_PREFIXTREE_H
