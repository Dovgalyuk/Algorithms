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
        Node* current_;

        explicit Iterator(Node* n) : current_(n) {}

    public:
        Iterator() : current_(nullptr) {}

        const std::string& operator*() const { return current_->value; }
        const std::string* operator->() const { return &current_->value; }

        Iterator& operator++() {
            if (!current_) return *this;
            if (current_->right) {
                current_ = current_->right;
                while (current_->left) {
                    current_ = current_->left;
                }
            }
            else {
                Node* p = current_->parent;
                while (p && current_ == p->right) {
                    current_ = p;
                    p = p->parent;
                }
                current_ = p;
            }
            return *this;
        }

        bool operator==(const Iterator& o) const { return current_ == o.current_; }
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
