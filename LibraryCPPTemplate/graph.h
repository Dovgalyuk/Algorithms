#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <stdexcept>
#include <istream>
#include "vector.h"

template <typename VertexData, typename EdgeData>
class Graph
{
    struct Cell
    {
        VertexData data{};
    };

    Vector<Vector<Cell>> matrix;
    size_t rows;
    size_t columns;
    size_t count;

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
            if (vertex >= graph->count)
                throw std::out_of_range("Vertex index out of range");

            size_t row = vertex / 2 / graph->columns;
            size_t column = vertex / 2 % graph->columns;
            size_t triangle = vertex % 2;

            if (triangle == 0)
            {
                neighbors[neighborCount++] = vertex + 1;

                if (row > 0)
                    neighbors[neighborCount++] =
                    ((row - 1) * graph->columns + column) * 2 + 1;

                if (column + 1 < graph->columns)
                    neighbors[neighborCount++] =
                    (row * graph->columns + column + 1) * 2 + 1;
            }
            else
            {
                neighbors[neighborCount++] = vertex - 1;

                if (column > 0)
                    neighbors[neighborCount++] =
                    (row * graph->columns + column - 1) * 2;

                if (row + 1 < graph->rows)
                    neighbors[neighborCount++] =
                    ((row + 1) * graph->columns + column) * 2;
            }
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

    Graph(size_t rows, size_t columns)
        : rows(rows), columns(columns), count(rows* columns * 2)
    {
        if (rows == 0 || columns == 0)
            throw std::invalid_argument("Invalid graph size");

        matrix.resize(rows);

        for (size_t i = 0; i < rows; ++i)
        {
            Vector<Cell> row;
            row.resize(columns * 2);
            matrix.set(i, row);
        }
    }

    size_t size() const
    {
        return count;
    }

    void resize(size_t newRows, size_t newColumns)
    {
        Graph temp(newRows, newColumns);

        size_t rowLimit = rows < newRows ? rows : newRows;
        size_t columnLimit = columns < newColumns ? columns : newColumns;

        for (size_t i = 0; i < rowLimit; ++i)
        {
            Vector<Cell> oldRow = matrix.get(i);
            Vector<Cell> newRow = temp.matrix.get(i);

            for (size_t j = 0; j < columnLimit * 2; ++j)
                newRow.set(j, oldRow.get(j));

            temp.matrix.set(i, newRow);
        }

        *this = temp;
    }

    void set_vertex_data(size_t vertex, VertexData data)
    {
        if (vertex >= count)
            throw std::out_of_range("Vertex index out of range");

        size_t rowIndex = vertex / (columns * 2);
        size_t columnIndex = vertex % (columns * 2);

        Vector<Cell> row = matrix.get(rowIndex);
        Cell cell = row.get(columnIndex);
        cell.data = data;

        row.set(columnIndex, cell);
        matrix.set(rowIndex, row);
    }

    VertexData get_vertex_data(size_t vertex) const
    {
        if (vertex >= count)
            throw std::out_of_range("Vertex index out of range");

        size_t rowIndex = vertex / (columns * 2);
        size_t columnIndex = vertex % (columns * 2);

        return matrix.get(rowIndex).get(columnIndex).data;
    }

    Vector<VertexData> get_vertex_data() const
    {
        Vector<VertexData> result;
        result.resize(count);

        for (size_t i = 0; i < count; ++i)
            result.set(i, get_vertex_data(i));

        return result;
    }

    Iterator neighbors(size_t vertex) const
    {
        return Iterator(this, vertex);
    }

    void read(std::istream& input)
    {
        Graph temp(rows, columns);

        for (size_t i = 0; i < count; ++i)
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