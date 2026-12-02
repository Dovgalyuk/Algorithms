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

    class Iterator {
        Node<Edge>* n; 
    public:
        Iterator(Node<Edge>* node = nullptr) : n(node) {}
        size_t operator*() const { return n->data.to; }
        E data() const { return n->data.weight; }
        Iterator& operator++() { n = n->next; return *this; }
        bool operator!=(const Iterator& o) const { return n != o.n; }
    };

    Graph(size_t n = 0) { resize(n); }
    Graph(size_t rows, size_t cols) { resize(rows * cols); }

    size_t size() const { return verts.size(); }

    void add_vertex() { verts.push_back(Vertex()); }
    void resize(size_t n) { verts.resize(n); }

    void setLabel(size_t v, const V& d) { if (v < size()) verts[v].label = d; }
    V getLabel(size_t v) const { return v < size() ? verts[v].label : V(); }

    std::vector<V> get_all_vertex_data() const {
        std::vector<V> res;
        res.resize(size());
        for (size_t i = 0; i < size(); ++i) res[i] = verts[i].label;
        return res;
    }

    void addEdge(size_t from, size_t to, const E& w = E()) {
        if (from >= size() || to >= size()) return;
        for (auto it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next) {
            if (it->data.to == to) {
                it->data.weight = w; // Теперь работает, т.к. begin() неконстантный
                return;
            }
        }
        verts[from].edges.push_back(Edge(to, w));
    }

    void remove_edge(size_t from, size_t to) {
        if (from >= size()) return;
        for (auto it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next) {
            if (it->data.to == to) {
                verts[from].edges.erase(it);
                return;
            }
        }
    }

    bool has_edge(size_t from, size_t to) const {
        if (from >= size()) return false;
        for (auto it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next)
            if (it->data.to == to) return true;
        return false;
    }

    E get_edge_data(size_t from, size_t to) const {
        if (from >= size()) return E();
        for (auto it = verts[from].edges.begin(); it != verts[from].edges.end(); it = it->next)
            if (it->data.to == to) return it->data.weight;
        return E();
    }

    void set_edge_data(size_t from, size_t to, const E& w) { addEdge(from, to, w); }

    void remove_vertex(size_t v) {
        if (v >= size()) return;
        for (size_t i = 0; i < size(); ++i) {
            if (i == v) continue;
            for (auto it = verts[i].edges.begin(); it != verts[i].edges.end(); ) {
                if (it->data.to == v) {
                    auto next = it->next;
                    verts[i].edges.erase(it);
                    it = next;
                }
                else {
                    if (it->data.to > v) --it->data.to;
                    it = it->next;
                }
            }
        }
        verts.erase(verts.begin() + v);
    }

    const List<Edge>& getEdges(size_t id) const {
        static List<Edge> empty;
        return id < size() ? verts[id].edges : empty;
    }

    Iterator begin(size_t v) { return v < size() ? Iterator(verts[v].edges.begin()) : Iterator(); }
    Iterator end(size_t) { return Iterator(); }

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
    struct Vertex {
        V label;
        List<Edge> edges;
    };
    std::vector<Vertex> verts;
};

#endif
