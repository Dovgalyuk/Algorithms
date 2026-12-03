#pragma once
#include "vector.h"
#include <istream>
#include <limits>
#include <stdexcept>
#include <utility>

template<class EdgeLabel, class VertexLabel>
class Graph
{
    using Index = std::size_t;
    struct Edge
    {
        Index target;
        EdgeLabel label;
    };
    struct Cell
    {
        VertexLabel label{};
        Vector<Edge> edges;
    };
    Vector<Vector<Cell>> rows;
    Index width = 1;
    Index count = 0;

    void checkVertex(Index vertex) const
    {
        if (vertex >= count) throw std::out_of_range("vertex");
    }

    const Cell &cell(Index v) const
    {
        checkVertex(v);
        return rows[v / width][v % width];
    }
    Cell &cell(Index v)
    {
        checkVertex(v);
        return rows[v / width][v % width];
    }
    Index findEdge(Index from, Index to) const
    {
        checkVertex(to);
        const auto &edges = cell(from).edges;
        for (Index i = 0; i < edges.size(); ++i)
            if (edges[i].target == to) return i;
        return edges.size();
    }

    static void updateEdgesAfterRemoval(Vector<Edge> &edges, Index removed)
    {
        Index index = 0;
        while (index < edges.size())
        {
            if (edges[index].target == removed)
            {
                edges.erase(index);
                continue;
            }
            if (edges[index].target > removed) --edges[index].target;
            ++index;
        }
    }

public:
    explicit Graph(Index vertices = 0) : Graph(1, vertices) {}
    Graph(Index height, Index columns)
    {
        if (columns && height > std::numeric_limits<Index>::max() / columns)
            throw std::length_error("grid dimensions");
        if (columns > 0) width = columns;
        count = height * columns;
        if (count > 0) rows.resize(height);
        for (Index i = 0; i < rows.size(); ++i) rows[i].resize(width);
    }
    Index size() const { return count; }
    Index addVertex(const VertexLabel &label = VertexLabel{})
    {
        Index row = count / width;
        if (row == rows.size()) rows.resize(row + 1);
        Cell added;
        added.label = label;
        rows[row].append(added);
        ++count;
        return count - 1;
    }
    void removeVertex(Index v)
    {
        checkVertex(v);
        for (Index source = 0; source < count; ++source)
            updateEdgesAfterRemoval(cell(source).edges, v);

        for (Index source = v + 1; source < count; ++source)
            cell(source - 1) = std::move(cell(source));
        auto &last = rows[(count - 1) / width];
        last.resize(last.size() - 1);
        if (last.size() == 0) rows.resize(rows.size() - 1);
        --count;
    }
    bool hasEdge(Index from, Index to) const
    {
        return findEdge(from, to) < cell(from).edges.size();
    }
    void addEdge(Index from, Index to, const EdgeLabel &label = EdgeLabel{})
    {
        Index i = findEdge(from, to);
        auto &edges = cell(from).edges;
        if (i == edges.size()) edges.append(Edge{to, label});
        else edges[i].label = label;
    }
    void removeEdge(Index from, Index to)
    {
        Index i = findEdge(from, to);
        auto &edges = cell(from).edges;
        if (i < edges.size()) edges.erase(i);
    }
    const EdgeLabel &edgeLabel(Index from, Index to) const
    {
        Index index = findEdge(from, to);
        return cell(from).edges[index].label;
    }
    void setEdgeLabel(Index from, Index to, const EdgeLabel &label)
    {
        Index index = findEdge(from, to);
        cell(from).edges[index].label = label;
    }
    const VertexLabel &vertexLabel(Index v) const { return cell(v).label; }
    void setVertexLabel(Index v, const VertexLabel &label) { cell(v).label = label; }
    Vector<VertexLabel> vertexLabels() const
    {
        Vector<VertexLabel> labels;
        for (Index v = 0; v < count; ++v) labels.append(cell(v).label);
        return labels;
    }
    struct NeighborIterator
    {
        const Vector<Edge> *edges;
        Index index;
        Index operator*() const { return (*edges)[index].target; }
        NeighborIterator &operator++()
        {
            ++index;
            return *this;
        }
        bool operator!=(const NeighborIterator &other) const
        {
            return edges != other.edges || index != other.index;
        }
    };
    struct Neighbors
    {
        const Vector<Edge> &edges;
        NeighborIterator begin() const { return {&edges, 0}; }
        NeighborIterator end() const { return {&edges, edges.size()}; }
    };
    Neighbors neighbors(Index v) const { return {cell(v).edges}; }

    friend std::istream &operator>>(std::istream &in, Graph &graph)
    {
        int vertices, arcs;
        if (!(in >> vertices >> arcs)) return in;
        if (vertices < 0 || arcs < 0)
        {
            in.setstate(std::ios::failbit);
            return in;
        }
        Graph next;
        for (int i = 0; i < vertices; ++i)
        {
            VertexLabel label{};
            if (!(in >> label)) return in;
            next.addVertex(label);
        }
        for (int i = 0; i < arcs; ++i)
        {
            int from, to;
            EdgeLabel label{};
            if (!(in >> from >> to >> label)) return in;
            if (from < 0 || to < 0 || from >= vertices || to >= vertices)
            {
                in.setstate(std::ios::failbit);
                return in;
            }
            next.addEdge(from, to, label);
        }
        graph = std::move(next);
        return in;
    }
};
