#ifndef GRAPH_H
#define GRAPH_H

#include <cstddef>
#include <iostream>
#include <vector>
#include "list.h"

template <typename V, typename E>
class Graph
{
public:
    struct Edge {
        size_t to;
        E weight;
        Edge(size_t t = 0, const E& w = E()) : to(t), weight(w) {}
    };

    // итератор по соседям вершины — просто обёртка над узлом списка
    struct EdgeIterator {
        Node<Edge>* node;
        EdgeIterator(Node<Edge>* n = nullptr) : node(n) {}
        Edge* operator->() { return &node->data; }
        Edge& operator*() { return node->data; }
        EdgeIterator& operator++() { node = node->next; return *this; }
        bool operator!=(const EdgeIterator& o) const { return node != o.node; }
        bool operator==(const EdgeIterator& o) const { return node == o.node; }
    };

    Graph(size_t n = 0) { resize(n); }
    Graph(size_t rows, size_t cols) { resize(rows * cols); }

    size_t size() const { return verts.size(); }
    void add_vertex() { verts.push_back(Vertex()); }
    void resize(size_t n) { verts.resize(n); }

    void setLabel(size_t v, const V& d) { if (v < size()) verts[v].label = d; }
    V getLabel(size_t v) const { return v < size() ? verts[v].label : V(); }

    std::vector<V> get_all_vertex_data() const {
        std::vector<V> res(size());
        for (size_t i = 0; i < size(); ++i) res[i] = verts[i].label;
        return res;
    }

    long long findLabel(const V& label) const {
        for (size_t i = 0; i < size(); ++i)
            if (verts[i].label == label) return (long long)i;
        return -1;
    }

    void addEdge(size_t from, size_t to, const E& w = E()) {
        if (from >= size() || to >= size()) return;
        for (Node<Edge>* it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next) {
            if (it->data.to == to) { it->data.weight = w; return; }
        }
        verts[from].edges.push_back(Edge(to, w));
    }

    void remove_edge(size_t from, size_t to) {
        if (from >= size()) return;
        for (Node<Edge>* it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next) {
            if (it->data.to == to) { verts[from].edges.erase(it); return; }
        }
    }

    bool has_edge(size_t from, size_t to) const {
        if (from >= size()) return false;
        for (Node<Edge>* it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next)
            if (it->data.to == to) return true;
        return false;
    }

    E get_edge_data(size_t from, size_t to) const {
        if (from >= size()) return E();
        for (Node<Edge>* it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next)
            if (it->data.to == to) return it->data.weight;
        return E();
    }

    void set_edge_data(size_t from, size_t to, const E& w) { addEdge(from, to, w); }

    void remove_vertex(size_t v) {
        if (v >= size()) return;
        for (size_t i = 0; i < size(); ++i) {
            if (i == v) continue;
            Node<Edge>* it = verts[i].edges.begin();
            while (it != verts[i].edges.end()) {
                Node<Edge>* next = it->next;
                if (it->data.to == v) verts[i].edges.erase(it);
                else if (it->data.to > v) --it->data.to;
                it = next;
            }
        }
        verts.erase(verts.begin() + v);
    }

    EdgeIterator edges_begin(size_t id) const { return EdgeIterator(verts[id].edges.begin()); }
    EdgeIterator edges_end(size_t id) const { return EdgeIterator(verts[id].edges.end()); }

    void read(std::istream& in) {
        size_t n, m;
        if (!(in >> n >> m)) return;
        resize(n);
        for (size_t i = 0; i < m; ++i) {
            size_t a, b; E w;
            in >> a >> b >> w;
            addEdge(a, b, w);
        }
    }

private:
    struct Vertex { V label; List<Edge> edges; };
    std::vector<Vertex> verts;
};

#endif
