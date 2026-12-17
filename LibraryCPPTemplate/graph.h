#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <istream>
#include <stdexcept>
#include <utility>
#include "list.h"
#include "vector.h"

template <typename VertexLabel, typename EdgeLabel>
class Graph
{
public:
    struct Edge
    {
        size_t to;
        EdgeLabel label;
    };

    struct NeighborIterator
    {
        const typename List<Edge>::Item *item;

        const Edge &operator*() const { return item->data(); }
        const Edge *operator->() const { return &item->data(); }

        NeighborIterator &operator++()
        {
            item = item->next();
            return *this;
        }

        bool operator==(const NeighborIterator &other) const
        {
            return item == other.item;
        }

        bool operator!=(const NeighborIterator &other) const
        {
            return item != other.item;
        }
    };

    struct Neighbors
    {
        const List<Edge> &edges;

        NeighborIterator begin() const { return {edges.first()}; }
        NeighborIterator end() const { return {nullptr}; }
    };

    explicit Graph(size_t count = 0);
    size_t size() const;
    size_t add_vertex(VertexLabel label);
    void remove_vertex(size_t index);
    const VertexLabel &vertex_label(size_t index) const;
    void set_vertex_label(size_t index, const VertexLabel &label);
    Vector<VertexLabel> vertex_labels() const;

    bool add_edge(size_t from, size_t to, const EdgeLabel &label);
    bool remove_edge(size_t from, size_t to);
    bool has_edge(size_t from, size_t to) const;
    const EdgeLabel &edge_label(size_t from, size_t to) const;
    void set_edge_label(size_t from, size_t to, const EdgeLabel &label);
    Neighbors neighbors(size_t from) const;

    bool read(std::istream &input);

private:
    struct Vertex
    {
        VertexLabel label{};
        List<Edge> outgoing;
    };

    Vector<Vertex> vertices;

    void check_vertex(size_t index) const;
    size_t find_vertex(const VertexLabel &label) const;
    const Edge *find_edge(size_t from, size_t to) const;
};

#include "graph.tpp"

#endif
