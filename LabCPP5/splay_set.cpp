#include "splay_set.h"


void SplaySet::rotateLeft(Node* x) {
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

void SplaySet::rotateRight(Node* x) {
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

void SplaySet::splay(Node* x) {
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

void SplaySet::insert(const std::string& value) {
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

SplaySet::Node* SplaySet::findNode(const std::string& value) {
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

bool SplaySet::contains(const std::string& value) {
    return findNode(value) != nullptr;
}

bool SplaySet::erase(const std::string& value) {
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

void SplaySet::clear() {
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

SplaySet::Iterator SplaySet::begin() const {
    std::vector<Node*> s;
    Node* n = root_;
    while (n) { s.push_back(n); n = n->left; }
    return Iterator(std::move(s));
}