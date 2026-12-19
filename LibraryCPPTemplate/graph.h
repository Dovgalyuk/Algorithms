#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <stdexcept>
#include <istream>
#include <utility>
#include "vector.h"

template <typename VertexData, typename EdgeData>
class Graph
{
    struct Cell
    {
        VertexData data{};
    };

    Vector<Cell> cells;
    size_t side;

    size_t point_index(size_t row, size_t column) const
    {
        return row * (side + 1) - row * (row - 1) / 2 + column;
    }

    size_t up_index(size_t row, size_t column) const
    {
        return row * side - row * (row - 1) / 2 + column;
    }

    size_t down_index(size_t row, size_t column) const
    {
        size_t upCount = side * (side + 1) / 2;
        return upCount + row * (side - 1) - row * (row - 1) / 2 + column;
    }

    bool neighbor_index(size_t vertex, size_t slot, size_t& result) const
    {
        size_t upCount = side * (side + 1) / 2;
        size_t row = 0;
        size_t column = 0;

        if (vertex < upCount)
        {
            while (vertex >= up_index(row, 0) + side - row)
                ++row;

            column = vertex - up_index(row, 0);

            if (slot == 0 && row > 0)
            {
                result = down_index(row - 1, column);
                return true;
            }

            if (slot == 1 && column > 0)
            {
                result = down_index(row, column - 1);
                return true;
            }

            if (slot == 2 && column + 1 < side - row)
            {
                result = down_index(row, column);
                return true;
            }
        }
        else
        {
            size_t index = vertex - upCount;

            while (index >= row * (side - 1) - row * (row - 1) / 2 + side - row - 1)
                ++row;

            column = index - (row * (side - 1) - row * (row - 1) / 2);

            if (slot == 0)
            {
                result = up_index(row, column);
                return true;
            }

            if (slot == 1)
            {
                result = up_index(row, column + 1);
                return true;
            }

            if (slot == 2)
            {
                result = up_index(row + 1, column);
                return true;
            }
        }

        return false;
    }

    void build()
    {
        cells.resize(side * side);
    }

public:
    class Iterator
    {
        const Graph* graph;
        size_t currentVertex;
        size_t candidate;

    public:
        Iterator(const Graph* graph, size_t vertex)
            : graph(graph), currentVertex(vertex), candidate(0)
        {
            if (vertex >= graph->size())
                throw std::out_of_range("Vertex index out of range");
        }

        bool has_next() const
        {
            for (size_t i = candidate; i < 3; ++i)
            {
                size_t neighbor;

                if (graph->neighbor_index(currentVertex, i, neighbor))
                    return true;
            }

            return false;
        }

        size_t next()
        {
            while (candidate < 3)
            {
                size_t neighbor;
                size_t current = candidate++;

                if (graph->neighbor_index(currentVertex, current, neighbor))
                    return neighbor;
            }

            throw std::out_of_range("No more neighbors");
        }
    };

    explicit Graph(size_t side)
        : side(side)
    {
        if (side == 0)
            throw std::invalid_argument("Invalid graph size");

        build();
    }

    size_t size() const
    {
        return cells.size();
    }

    void resize(size_t newSide)
    {
        Graph temp(newSide);
        size_t commonSide = side < newSide ? side : newSide;

        for (size_t row = 0; row < commonSide; ++row)
        {
            for (size_t column = 0; column < commonSide - row; ++column)
            {
                temp.cells.set(temp.up_index(row, column),
                    cells.get(up_index(row, column)));
            }
        }

        for (size_t row = 0; row + 1 < commonSide; ++row)
        {
            for (size_t column = 0; column + 1 < commonSide - row; ++column)
            {
                temp.cells.set(temp.down_index(row, column),
                    cells.get(down_index(row, column)));
            }
        }

        *this = temp;
    }

    void set_vertex_data(size_t vertex, VertexData data)
    {
        if (vertex >= size())
            throw std::out_of_range("Vertex index out of range");

        Cell cell = cells.get(vertex);
        cell.data = data;
        cells.set(vertex, cell);
    }

    VertexData get_vertex_data(size_t vertex) const
    {
        if (vertex >= size())
            throw std::out_of_range("Vertex index out of range");

        return cells.get(vertex).data;
    }

    Vector<VertexData> get_vertex_data() const
    {
        Vector<VertexData> result;
        result.resize(size());

        for (size_t i = 0; i < size(); ++i)
            result.set(i, get_vertex_data(i));

        return result;
    }

    Iterator neighbors(size_t vertex) const
    {
        return Iterator(this, vertex);
    }

    void read(std::istream& input)
    {
        Graph temp(side);

        for (size_t i = 0; i < size(); ++i)
        {
            VertexData data;
            input >> data;

            if (!input)
                throw std::runtime_error("Invalid graph input");

            temp.set_vertex_data(i, data);
        }

        *this = temp;
    }
};

#endif