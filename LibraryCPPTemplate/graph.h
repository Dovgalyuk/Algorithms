#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H
#include "vector.h"
#include <istream>
#include <iterator>
#include <stdexcept>

// Directed graph. Template arguments: vertex label, edge label.
// A separate presence flag allows zero-valued edge labels.
template <typename VertexLabel, typename EdgeLabel> class Graph
{
    struct Cell
    {
        bool present = false;
        EdgeLabel label = EdgeLabel();
    };
    typedef Vector<Cell> Row;
    typedef Vector<Row> Matrix;
    Vector<VertexLabel> labels_;
    Matrix edges_;
    void check(size_t vertex) const
    {
        if (vertex >= size()) throw std::out_of_range("Graph vertex");
    }
    void resizeStorage(size_t count, const VertexLabel *newLabel)
    {
        Vector<VertexLabel> labels;
        Matrix edges;
        labels.resize(count);
        edges.resize(count);
        for (size_t i = 0; i < count; i++)
        {
            edges[i].resize(count);
            if (i < size()) labels[i] = labels_[i];
            for (size_t j = 0; j < count && i < size() && j < size(); j++)
                edges[i][j] = edges_[i][j];
        }
        if (newLabel) labels[count - 1] = *newLabel;
        labels_.swap(labels);
        edges_.swap(edges);
    }
public:
    explicit Graph(size_t count = 0) { resize(count); }
    Graph(const Graph &a) = default;
    Graph &operator=(const Graph &a)
    {
        if (this != &a) { Graph copy(a); swap(copy); }
        return *this;
    }
    size_t size() const { return labels_.size(); }
    void swap(Graph &a) noexcept
    {
        labels_.swap(a.labels_);
        edges_.swap(a.edges_);
    }
    // Keeps the first min(old,new) vertices and their edges.
    // Resizing or deleting vertices invalidates neighbor iterators.
    void resize(size_t count) { resizeStorage(count, nullptr); }
    size_t addVertex(const VertexLabel &label)
    {
        size_t index = size();
        resizeStorage(index + 1, &label);
        return index;
    }
    // Removes incident edges; indices after vertex decrease by one.
    void removeVertex(size_t vertex)
    {
        check(vertex);
        Graph copy(size() - 1);
        for (size_t i = 0; i < copy.size(); i++)
        {
            size_t oldI = i < vertex ? i : i + 1;
            copy.labels_[i] = labels_[oldI];
            for (size_t j = 0; j < copy.size(); j++)
            {
                size_t oldJ = j < vertex ? j : j + 1;
                copy.edges_[i][j] = edges_[oldI][oldJ];
            }
        }
        swap(copy);
    }
    void addEdge(size_t from, size_t to, const EdgeLabel &label = EdgeLabel())
    {
        check(from); check(to);
        edges_[from][to].label = label;
        edges_[from][to].present = true;
    }
    void removeEdge(size_t from, size_t to)
    {
        check(from); check(to);
        edges_[from][to].present = false;
    }
    bool hasEdge(size_t from, size_t to) const
    {
        check(from); check(to);
        return edges_[from][to].present;
    }
    const EdgeLabel &getEdgeLabel(size_t from, size_t to) const
    {
        if (!hasEdge(from, to)) throw std::out_of_range("Edge does not exist");
        return edges_[from][to].label;
    }
    void setEdgeLabel(size_t from, size_t to, const EdgeLabel &label)
    {
        if (!hasEdge(from, to)) throw std::out_of_range("Edge does not exist");
        edges_[from][to].label = label;
    }
    const VertexLabel &getVertexLabel(size_t vertex) const
    {
        check(vertex); return labels_[vertex];
    }
    void setVertexLabel(size_t vertex, const VertexLabel &label)
    {
        check(vertex); labels_[vertex] = label;
    }
    Vector<VertexLabel> vertexLabels() const { return labels_; }
    // Outgoing neighbors, in increasing index order. No mutation during traversal.
    struct NeighborIterator
    {
        typedef std::input_iterator_tag iterator_category;
        typedef size_t value_type;
        typedef std::ptrdiff_t difference_type;
        typedef const size_t *pointer;
        typedef const size_t &reference;
        const Graph *graph;
        size_t from;
        size_t index;
        NeighborIterator() : graph(nullptr), from(0), index(0) {}
        NeighborIterator(const Graph *g, size_t f, size_t i) : graph(g), from(f), index(i)
        {
            skip();
        }
        void skip()
        {
            while (index < graph->size() && !graph->hasEdge(from, index)) index++;
        }
        reference operator*() const { return index; }
        pointer operator->() const { return &index; }
        NeighborIterator &operator++() { index++; skip(); return *this; }
        NeighborIterator operator++(int)
        {
            NeighborIterator old = *this; ++(*this); return old;
        }
        bool operator==(const NeighborIterator &a) const
        {
            return graph == a.graph && from == a.from && index == a.index;
        }
        bool operator!=(const NeighborIterator &a) const { return !(*this == a); }
    };
    struct Neighbors
    {
        const Graph *graph;
        size_t from;
        NeighborIterator begin() const { return NeighborIterator(graph, from, 0); }
        NeighborIterator end() const { return NeighborIterator(graph, from, graph->size()); }
    };
    Neighbors neighbors(size_t vertex) const
    {
        check(vertex); return Neighbors{this, vertex};
    }
    // Format: n m, n distinct labels, then m lines: fromLabel toLabel edgeLabel.
    // read requires >> and == for labels. Repeated edges replace their labels.
    void read(std::istream &input)
    {
        long long n = 0, m = 0;
        if (!(input >> n >> m) || n < 0 || m < 0)
            throw std::runtime_error("Expected non-negative n and m");
        Graph copy(static_cast<size_t>(n));
        for (size_t i = 0; i < copy.size(); i++)
        {
            if (!(input >> copy.labels_[i])) throw std::runtime_error("Missing vertex label");
            for (size_t j = 0; j < i; j++)
                if (copy.labels_[j] == copy.labels_[i]) throw std::runtime_error("Duplicate vertex label");
        }
        for (long long i = 0; i < m; i++)
        {
            VertexLabel from, to;
            EdgeLabel label;
            if (!(input >> from >> to >> label)) throw std::runtime_error("Invalid edge");
            size_t a = copy.size(), b = copy.size();
            for (size_t j = 0; j < copy.size(); j++)
            {
                if (copy.labels_[j] == from) a = j;
                if (copy.labels_[j] == to) b = j;
            }
            copy.addEdge(a, b, label);
        }
        swap(copy);
    }
};
#endif
