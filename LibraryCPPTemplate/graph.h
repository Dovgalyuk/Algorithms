#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <map>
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
        size_t neighbors[3]{};
        size_t neighborCount = 0;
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

    void add_neighbor(size_t first, size_t second)
    {
        Cell firstCell = cells.get(first);
        Cell secondCell = cells.get(second);

        firstCell.neighbors[firstCell.neighborCount++] = second;
        secondCell.neighbors[secondCell.neighborCount++] = first;

        cells.set(first, firstCell);
        cells.set(second, secondCell);
    }

    void build()
    {
        cells.resize(side * side);
        Vector<Triangle> triangles;
        triangles.resize(side * side);

        for (size_t row = 0; row < side; ++row)
        {
            for (size_t column = 0; column < side - row; ++column)
            {
                Triangle triangle{ {
                    point_index(row, column),
                    point_index(row + 1, column),
                    point_index(row, column + 1)
                } };
                triangles.set(up_index(row, column), triangle);
            }
        }

        for (size_t row = 0; row + 1 < side; ++row)
        {
            for (size_t column = 0; column + 1 < side - row; ++column)
            {
                Triangle triangle{ {
                    point_index(row + 1, column),
                    point_index(row, column + 1),
                    point_index(row + 1, column + 1)
                } };
                triangles.set(down_index(row, column), triangle);
            }
        }

        std::map<std::pair<size_t, size_t>, size_t> edges;

        for (size_t i = 0; i < triangles.size(); ++i)
        {
            Triangle triangle = triangles.get(i);

            for (size_t edge = 0; edge < 3; ++edge)
            {
                size_t first = triangle.vertices[edge];
                size_t second = triangle.vertices[(edge + 1) % 3];

                if (first > second)
                {
                    size_t temp = first;
                    first = second;
                    second = temp;
                }

                std::pair<size_t, size_t> key(first, second);
                auto found = edges.find(key);

                if (found == edges.end())
                    edges[key] = i;
                else
                    add_neighbor(i, found->second);
            }
        }
    }

public:
    class Iterator
    {
        size_t neighbors[3];
        size_t current;
        size_t neighborCount;

    public:
        Iterator(const Graph* graph, size_t vertex)
            : current(0), neighborCount(0)
        {
            if (vertex >= graph->size())
                throw std::out_of_range("Vertex index out of range");

            Cell cell = graph->cells.get(vertex);
            neighborCount = cell.neighborCount;

            for (size_t i = 0; i < neighborCount; ++i)
                neighbors[i] = cell.neighbors[i];
        }

        bool has_next() const
        {
            return current < neighborCount;
        }

        size_t next()
        {
            if (!has_next())
                throw std::out_of_range("No more neighbors");

            return neighbors[current++];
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
