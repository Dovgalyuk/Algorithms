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

inline void SplaySet::rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    if (!x->parent) root_ = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

inline void SplaySet::rotateRight(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    y->parent = x->parent;
    if (!x->parent) root_ = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->right = x;
    x->parent = y;
}

inline void SplaySet::splay(Node* x) {
    while (x->parent) {
        Node* p = x->parent;
        Node* g = p->parent;
        if (!g) {
            if (x == p->left) rotateRight(p);
            else rotateLeft(p);
        }
        else if (x == p->left && p == g->left) {
            rotateRight(g); rotateRight(p);
        }
        else if (x == p->right && p == g->right) {
            rotateLeft(g); rotateLeft(p);
        }
        else if (x == p->left && p == g->right) {
            rotateRight(p); rotateLeft(g);
        }
        else {
            rotateLeft(p); rotateRight(g);
        }
    }
}

inline void SplaySet::insert(const std::string& value) {
    if (!root_) { root_ = new Node(value); count_ = 1; return; }
    Node* cur = root_;
    Node* parent = nullptr;
    while (cur) {
        parent = cur;
        if (value == cur->value) { splay(cur); return; }
        cur = (value < cur->value) ? cur->left : cur->right;
    }
    Node* n = new Node(value);
    n->parent = parent;
    if (value < parent->value) parent->left = n;
    else parent->right = n;
    splay(n);
    ++count_;
}

inline SplaySet::Node* SplaySet::findNode(const std::string& value) {
    Node* cur = root_;
    Node* last = nullptr;
    while (cur) {
        last = cur;
        if (value == cur->value) break;
        cur = (value < cur->value) ? cur->left : cur->right;
    }
    if (last) splay(last);
    if (last && last->value == value) return last;
    return nullptr;
}

inline bool SplaySet::contains(const std::string& value) {
    return findNode(value) != nullptr;
}

inline bool SplaySet::erase(const std::string& value) {
    Node* n = findNode(value);
    if (!n) return false;
    Node* L = n->left;
    Node* R = n->right;
    if (L) L->parent = nullptr;
    if (R) R->parent = nullptr;
    if (L) {
        root_ = L;
        Node* m = L;
        while (m->right) m = m->right;
        splay(m);
        m->right = R;
        if (R) R->parent = m;
    }
    else {
        root_ = R;
    }
    delete n;
    --count_;
    return true;
}

inline void SplaySet::clear() {
    if (!root_) { count_ = 0; return; }
    std::vector<Node*> st{ root_ };
    while (!st.empty()) {
        Node* n = st.back(); st.pop_back();
        if (n->left)  st.push_back(n->left);
        if (n->right) st.push_back(n->right);
        delete n;
    }
    root_ = nullptr;
    count_ = 0;
}

inline SplaySet::Iterator SplaySet::begin() const {
    std::vector<Node*> s;
    Node* n = root_;
    while (n) { s.push_back(n); n = n->left; }
    return Iterator(std::move(s));
}