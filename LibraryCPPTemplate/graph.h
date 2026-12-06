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
    static constexpr int directions = 6;

    struct Cell
    {
        VertexLabel label{};
        EdgeLabel edgeLabels[directions]{};
        bool present = true;
    };

    Vector<Vector<Cell>> rows;
    Index width = 1;
    Index slots = 0;
    Index count = 0;

    Cell &cell(Index v) { return rows[v / width][v % width]; }
    const Cell &cell(Index v) const { return rows[v / width][v % width]; }
    void checkVertex(Index v) const
    {
        if (v >= slots || !cell(v).present) throw std::out_of_range("vertex");
    }

    Index neighbor(Index from, int direction) const
    {
        static const int dx[] = {1, 0, -1, -1, 0, 1};
        static const int dy[] = {0, 1, 1, 0, -1, -1};
        Index row = from / width;
        Index column = from % width;
        if (dx[direction] < 0 && column == 0) return slots;
        if (dx[direction] > 0 && column + 1 == width) return slots;
        if (dy[direction] < 0 && row == 0) return slots;
        if (dy[direction] > 0 && row + 1 == rows.size()) return slots;

        column += dx[direction];
        row += dy[direction];
        if (column >= rows[row].size()) return slots;
        Index target = row * width + column;
        if (!cell(target).present) return slots;
        return target;
    }

    int directionTo(Index from, Index to) const
    {
        checkVertex(from);
        checkVertex(to);
        for (int d = 0; d < directions; ++d)
            if (neighbor(from, d) == to) return d;
        return directions;
    }

public:
    explicit Graph(Index vertices = 0) : Graph(1, vertices) {}
    Graph(Index height, Index columns)
    {
        if (columns && height > std::numeric_limits<Index>::max() / columns)
            throw std::length_error("grid dimensions");
        if (columns) width = columns;
        count = slots = height * columns;
        if (slots) rows.resize(height);
        for (Index r = 0; r < rows.size(); ++r) rows[r].resize(width);
    }
    Index size() const { return count; }
    Index addVertex(const VertexLabel &label = VertexLabel{})
    {
        Cell added;
        added.label = label;
        if (count < slots)
        {
            for (Index v = 0; v < slots; ++v)
            {
                if (cell(v).present) continue;
                cell(v) = std::move(added);
                ++count;
                return v;
            }
        }
        Index row = slots / width;
        if (row == rows.size()) rows.resize(row + 1);
        rows[row].append(added);
        ++count;
        return slots++;
    }
    void removeVertex(Index v)
    {
        checkVertex(v);
        for (int d = 0; d < directions; ++d)
        {
            Index other = neighbor(v, d);
            if (other != slots) cell(other).edgeLabels[(d + 3) % directions] = EdgeLabel{};
        }
        cell(v).present = false;
        --count;
    }
    bool hasEdge(Index from, Index to) const { return directionTo(from, to) != directions; }
    const EdgeLabel &edgeLabel(Index from, Index to) const
    {
        int d = directionTo(from, to);
        if (d == directions) throw std::out_of_range("edge");
        return cell(from).edgeLabels[d];
    }
    void setEdgeLabel(Index from, Index to, const EdgeLabel &label)
    {
        int d = directionTo(from, to);
        if (d == directions) throw std::out_of_range("edge");
        cell(from).edgeLabels[d] = label;
    }
    const VertexLabel &vertexLabel(Index v) const
    {
        checkVertex(v);
        return cell(v).label;
    }
    void setVertexLabel(Index v, const VertexLabel &label)
    {
        checkVertex(v);
        cell(v).label = label;
    }
    Vector<VertexLabel> vertexLabels() const
    {
        Vector<VertexLabel> labels;
        for (Index v = 0; v < slots; ++v)
            if (cell(v).present) labels.append(cell(v).label);
        return labels;
    }

    struct NeighborIterator
    {
        const Graph *graph;
        Index source;
        int direction;

        void skipMissing()
        {
            while (direction < directions && graph->neighbor(source, direction) == graph->slots)
                ++direction;
        }
        Index operator*() const { return graph->neighbor(source, direction); }
        NeighborIterator &operator++()
        {
            ++direction;
            skipMissing();
            return *this;
        }
        bool operator!=(const NeighborIterator &other) const
        {
            return graph != other.graph || source != other.source || direction != other.direction;
        }
    };
    struct Neighbors
    {
        const Graph *graph;
        Index source;
        NeighborIterator begin() const
        {
            NeighborIterator it{graph, source, 0};
            it.skipMissing();
            return it;
        }
        NeighborIterator end() const { return {graph, source, directions}; }
    };
    Neighbors neighbors(Index v) const
    {
        checkVertex(v);
        return {this, v};
    }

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
            if (from < 0 || to < 0 || from >= vertices || to >= vertices || !next.hasEdge(from, to))
            {
                in.setstate(std::ios::failbit);
                return in;
            }
            next.setEdgeLabel(from, to, label);
        }
        graph = std::move(next);
        return in;
    }
};
