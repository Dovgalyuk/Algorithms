#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <istream>
#include <stdexcept>
#include "vector.h"

template <typename EdgeMark, typename VertexMark>
class Graph
{
private:
    struct Edge
    {
        bool exists;
        EdgeMark mark;

        Edge()
        {
            exists = false;
            mark = EdgeMark();
        }
    };

    typedef Vector<Edge> EdgeVector;
    typedef Vector<VertexMark> VertexVector;

    EdgeVector edges;
    VertexVector marks;
    size_t vertex_count;
    size_t rows;
    size_t columns;

    size_t index(size_t from, size_t to) const
    {
        return from * vertex_count + to;
    }

    void check_vertex(size_t vertex) const
    {
        if (vertex >= vertex_count)
            throw std::out_of_range("vertex out of range");
    }

public:
    class NeighborIterator
    {
    private:
        const Graph *graph;
        size_t vertex;
        size_t current;

        void skip_missing()
        {
            while (current < graph->vertex_count &&
                   !graph->has_edge(vertex, current))
            {
                current++;
            }
        }

    public:
        NeighborIterator(const Graph *g, size_t v)
        {
            graph = g;
            vertex = v;
            current = 0;
            skip_missing();
        }

        bool has_next() const
        {
            return current < graph->vertex_count;
        }

        size_t next()
        {
            if (!has_next())
                throw std::out_of_range("no more neighbors");

            size_t result = current;
            current++;
            skip_missing();

            return result;
        }
    };

    Graph(size_t count)
    {
        vertex_count = count;
        rows = 0;
        columns = 0;

        edges.resize(count * count);
        marks.resize(count);
    }

    Graph(size_t row_count, size_t column_count)
    {
        rows = row_count;
        columns = column_count;
        vertex_count = rows * columns;

        edges.resize(vertex_count * vertex_count);
        marks.resize(vertex_count);
    }

    size_t add_vertex(VertexMark mark = VertexMark())
    {
        size_t old_count = vertex_count;
        size_t new_count = old_count + 1;

        EdgeVector new_edges;
        new_edges.resize(new_count * new_count);

        for (size_t i = 0; i < old_count; i++)
        {
            for (size_t j = 0; j < old_count; j++)
            {
                new_edges.set(i * new_count + j,
                              edges.get(i * old_count + j));
            }
        }

        edges = new_edges;

        marks.resize(new_count);
        marks.set(old_count, mark);

        vertex_count = new_count;
        rows = 0;
        columns = 0;

        return old_count;
    }

    void add_edge(size_t from, size_t to, EdgeMark mark)
    {
        check_vertex(from);
        check_vertex(to);

        Edge edge;
        edge.exists = true;
        edge.mark = mark;

        edges.set(index(from, to), edge);
    }

    bool has_edge(size_t from, size_t to) const
    {
        check_vertex(from);
        check_vertex(to);

        return edges.get(index(from, to)).exists;
    }

    void remove_edge(size_t from, size_t to)
    {
        check_vertex(from);
        check_vertex(to);

        Edge edge;
        edge.exists = false;
        edge.mark = EdgeMark();

        edges.set(index(from, to), edge);
    }

    void set_edge_mark(size_t from, size_t to, EdgeMark mark)
    {
        check_vertex(from);
        check_vertex(to);

        Edge edge = edges.get(index(from, to));

        if (!edge.exists)
            throw std::invalid_argument("edge does not exist");

        edge.mark = mark;
        edges.set(index(from, to), edge);
    }

    EdgeMark get_edge_mark(size_t from, size_t to) const
    {
        check_vertex(from);
        check_vertex(to);

        Edge edge = edges.get(index(from, to));

        if (!edge.exists)
            throw std::invalid_argument("edge does not exist");

        return edge.mark;
    }

    void set_vertex_mark(size_t vertex, VertexMark mark)
    {
        check_vertex(vertex);
        marks.set(vertex, mark);
    }

    VertexMark get_vertex_mark(size_t vertex) const
    {
        check_vertex(vertex);
        return marks.get(vertex);
    }

    void remove_vertex(size_t vertex)
    {
        check_vertex(vertex);

        size_t new_count = vertex_count - 1;

        EdgeVector new_edges;
        new_edges.resize(new_count * new_count);

        for (size_t i = 0; i < vertex_count; i++)
        {
            if (i == vertex)
                continue;

            for (size_t j = 0; j < vertex_count; j++)
            {
                if (j == vertex)
                    continue;

                size_t new_i = i;
                size_t new_j = j;

                if (i > vertex)
                    new_i--;

                if (j > vertex)
                    new_j--;

                new_edges.set(new_i * new_count + new_j,
                              edges.get(index(i, j)));
            }
        }

        VertexVector new_marks;
        new_marks.resize(new_count);

        for (size_t i = 0; i < vertex_count; i++)
        {
            if (i == vertex)
                continue;

            size_t new_i = i;

            if (i > vertex)
                new_i--;

            new_marks.set(new_i, marks.get(i));
        }

        edges = new_edges;
        marks = new_marks;
        vertex_count = new_count;

        rows = 0;
        columns = 0;
    }

    NeighborIterator neighbors(size_t vertex) const
    {
        check_vertex(vertex);
        return NeighborIterator(this, vertex);
    }

    Vector<VertexMark> vertex_marks() const
    {
        return marks;
    }

    static Graph read(std::istream &input)
    {
        size_t count;

        if (!(input >> count))
            throw std::runtime_error("invalid graph input");

        Graph graph(count);

        size_t from;
        size_t to;
        EdgeMark mark;

        while (input >> from)
        {
            if (!(input >> to >> mark))
                throw std::runtime_error("ivalid edge input");

            graph.add_edge(from, to, mark);
        }

        if (!input.eof())
            throw std::runtime_error("invalid graph input");

        return graph;
    }
};

#endif