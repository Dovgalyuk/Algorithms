#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <istream>
#include <stdexcept>
#include "vector.h"

template <typename VertexData, typename EdgeData>
class Graph
{
    struct Cell
    {
        bool exists = false;
        EdgeData data{};
    };

    Vector<Vector<Cell>> matrix;
    Vector<VertexData> vertices;
    size_t count;

public:
    class Iterator
    {
        const Graph* graph;
        size_t vertex;
        size_t current;

    public:
        Iterator(const Graph* graph, size_t vertex)
            : graph(graph), vertex(vertex), current(0)
        {
            while (current < graph->count &&
                !graph->has_edge(vertex, current))
                ++current;
        }

        bool has_next() const
        {
            return current < graph->count;
        }

        size_t next()
        {
            if (!has_next())
                throw std::out_of_range("No more neighbors");

            size_t result = current;
            ++current;

            while (current < graph->count &&
                !graph->has_edge(vertex, current))
                ++current;

            return result;
        }
    };

    explicit Graph(size_t size) : count(size)
    {
        vertices.resize(size);
        matrix.resize(size);

        for (size_t i = 0; i < size; ++i)
        {
            Vector<Cell> row;
            row.resize(size);
            matrix.set(i, row);
        }
    }

    Graph(size_t rows, size_t columns)
        : Graph(rows* columns)
    {
    }

    size_t size() const
    {
        return count;
    }

    void resize(size_t size)
    {
        Graph temp(size);

        size_t limit = count < size ? count : size;

        for (size_t i = 0; i < limit; ++i)
        {
            temp.vertices.set(i, vertices.get(i));

            Vector<Cell> oldRow = matrix.get(i);
            Vector<Cell> newRow = temp.matrix.get(i);

            for (size_t j = 0; j < limit; ++j)
                newRow.set(j, oldRow.get(j));

            temp.matrix.set(i, newRow);
        }

        *this = temp;
    }

    void add_vertex(VertexData data = VertexData())
    {
        Graph temp(count + 1);

        for (size_t i = 0; i < count; ++i)
        {
            temp.vertices.set(i, vertices.get(i));

            Vector<Cell> oldRow = matrix.get(i);
            Vector<Cell> newRow = temp.matrix.get(i);

            for (size_t j = 0; j < count; ++j)
                newRow.set(j, oldRow.get(j));

            temp.matrix.set(i, newRow);
        }

        temp.vertices.set(count, data);
        *this = temp;
    }

    void add_edge(size_t from, size_t to, EdgeData data = EdgeData())
    {
        Vector<Cell> row = matrix.get(from);
        Cell cell = row.get(to);
        cell.exists = true;
        cell.data = data;
        row.set(to, cell);
        matrix.set(from, row);
    }

    void remove_edge(size_t from, size_t to)
    {
        Vector<Cell> row = matrix.get(from);
        row.set(to, Cell());
        matrix.set(from, row);
    }

    void remove_vertex(size_t vertex)
    {
        Graph temp(count - 1);

        for (size_t i = 0, ni = 0; i < count; ++i)
        {
            if (i == vertex)
                continue;

            temp.vertices.set(ni, vertices.get(i));

            Vector<Cell> old_row = matrix.get(i);
            Vector<Cell> new_row;
            new_row.resize(count - 1);

            for (size_t j = 0, nj = 0; j < count; ++j)
            {
                if (j == vertex)
                    continue;

                new_row.set(nj, old_row.get(j));
                ++nj;
            }

            temp.matrix.set(ni, new_row);
            ++ni;
        }

        *this = temp;
    }

    bool has_edge(size_t from, size_t to) const
    {
        return matrix.get(from).get(to).exists;
    }

    void set_edge_data(size_t from, size_t to, EdgeData data)
    {
        Vector<Cell> row = matrix.get(from);
        Cell cell = row.get(to);
        cell.data = data;
        row.set(to, cell);
        matrix.set(from, row);
    }

    EdgeData get_edge_data(size_t from, size_t to) const
    {
        return matrix.get(from).get(to).data;
    }

    void set_vertex_data(size_t vertex, VertexData data)
    {
        vertices.set(vertex, data);
    }

    VertexData get_vertex_data(size_t vertex) const
    {
        return vertices.get(vertex);
    }

    Vector<VertexData> get_vertex_data() const
    {
        return vertices;
    }

    Iterator neighbors(size_t vertex) const
    {
        return Iterator(this, vertex);
    }

    void read(std::istream& input)
    {
        size_t n;
        input >> n;

        Graph temp(n);

        for (size_t i = 0; i < n; ++i)
        {
            VertexData data;
            input >> data;
            temp.set_vertex_data(i, data);
        }

        for (size_t i = 0; i < n; ++i)
        {
            for (size_t j = 0; j < n; ++j)
            {
                EdgeData data;
                input >> data;

                if (data != EdgeData())
                    temp.add_edge(i, j, data);
            }
        }

        *this = temp;
    }
};

#endif
