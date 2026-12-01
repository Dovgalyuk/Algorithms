#pragma once
#include <string>
#include <vector>
#include <cstddef>

class SplaySet {
    struct Node {
        std::string value;
        Node* left = nullptr;
        Node* right = nullptr;
        Node* parent = nullptr;
        explicit Node(const std::string& v) : value(v) {}
    };

public:
    class Iterator {
        friend class SplaySet;
        std::vector<Node*> stack_;
        explicit Iterator(std::vector<Node*> s) : stack_(std::move(s)) {}
    public:
        Iterator() = default;

        const std::string& operator*() const { return stack_.back()->value; }
        const std::string* operator->() const { return &stack_.back()->value; }

        Iterator& operator++() {
            Node* n = stack_.back();
            stack_.pop_back();
            Node* r = n->right;
            while (r) { stack_.push_back(r); r = r->left; }
            return *this;
        }
        bool operator==(const Iterator& o) const {
            if (stack_.empty() && o.stack_.empty()) return true;
            if (stack_.empty() != o.stack_.empty()) return false;
            return stack_.back() == o.stack_.back();
        }
        bool operator!=(const Iterator& o) const { return !(*this == o); }
    };

    SplaySet() = default;
    ~SplaySet() { clear(); }
    SplaySet(const SplaySet&) = delete;
    SplaySet& operator=(const SplaySet&) = delete;

    void   insert(const std::string& value);
    bool   contains(const std::string& value);
    bool   erase(const std::string& value);
    size_t size()  const { return count_; }
    bool   empty() const { return count_ == 0; }
    void   clear();

    Iterator begin() const;
    Iterator end()   const { return Iterator(); }

private:
    Node* root_ = nullptr;
    size_t count_ = 0;

    void rotateLeft(Node* x);
    void rotateRight(Node* x);
    void splay(Node* x);
    Node* findNode(const std::string& value);
};
