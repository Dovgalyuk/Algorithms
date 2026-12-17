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

    struct Triangle
    {
        size_t vertices[3];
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

    Triangle triangle(size_t index) const
    {
        size_t upCount = side * (side + 1) / 2;
        size_t row = 0;
        size_t column = 0;

        if (index < upCount)
        {
            while (index >= up_index(row, 0) + side - row)
                ++row;

            column = index - up_index(row, 0);

            return Triangle{ {
                point_index(row, column),
                point_index(row + 1, column),
                point_index(row, column + 1)
            } };
        }

        index -= upCount;

        while (index >= row * (side - 1) - row * (row - 1) / 2 + side - row - 1)
            ++row;

        column = index - (row * (side - 1) - row * (row - 1) / 2);

        return Triangle{ {
            point_index(row + 1, column),
            point_index(row, column + 1),
            point_index(row + 1, column + 1)
        } };
    }

    bool are_neighbors(size_t first, size_t second) const
    {
        Triangle firstTriangle = triangle(first);
        Triangle secondTriangle = triangle(second);
        size_t common = 0;

        for (size_t i = 0; i < 3; ++i)
        {
            for (size_t j = 0; j < 3; ++j)
            {
                if (firstTriangle.vertices[i] == secondTriangle.vertices[j])
                {
                    ++common;
                    break;
                }
            }
        }

        return common == 2;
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
            for (size_t i = candidate; i < graph->size(); ++i)
            {
                if (i != currentVertex && graph->are_neighbors(currentVertex, i))
                    return true;
            }

            return false;
        }

        size_t next()
        {
            while (candidate < graph->size())
            {
                size_t current = candidate++;

                if (current != currentVertex && graph->are_neighbors(currentVertex, current))
                    return current;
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