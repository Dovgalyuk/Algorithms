#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include "vector.h"

#include <cstddef>
#include <istream>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>

template <typename EdgeMark, typename VertexMark>
class Graph
{
private:
    struct Edge
    {
        bool exists;
        EdgeMark mark;

        Edge()
            : exists(false), mark()
        {
        }
    };

public:
    class NeighborIterator
    {
    public:
        NeighborIterator()
            : graph_(nullptr), source_(0), current_(0)
        {
        }

        std::string operator*() const
        {
            if (graph_ == nullptr || current_ >= graph_->size())
                throw std::out_of_range("Neighbor iterator is out of range");
            return graph_->vertex_names_.get(current_);
        }

        NeighborIterator &operator++()
        {
            if (graph_ != nullptr && current_ < graph_->size())
                ++current_;
            seek_next();
            return *this;
        }

        NeighborIterator operator++(int)
        {
            NeighborIterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const NeighborIterator &a) const
        {
            return graph_ == a.graph_ && source_ == a.source_ && current_ == a.current_;
        }

        bool operator!=(const NeighborIterator &a) const
        {
            return !(*this == a);
        }

        size_t get_neighbor_index() const
        {
            if (graph_ == nullptr || current_ >= graph_->size())
                throw std::out_of_range("Neighbor iterator is out of range");
            return current_;
        }

    private:
        const Graph *graph_;
        size_t source_;
        size_t current_;
        Vector<Edge> row_;

        NeighborIterator(const Graph *graph, size_t source, size_t current)
            : graph_(graph), source_(source), current_(current), row_()
        {
            if (graph_ != nullptr && source_ < graph_->size())
                row_ = graph_->adjacency_.get(source_);
            seek_next();
        }

        void seek_next()
        {
            if (graph_ == nullptr)
                return;

            while (current_ < graph_->size() && !row_.get(current_).exists)
                ++current_;
        }

        friend class Graph;
    };

    Graph()
        : vertex_names_(), vertex_marks_(), adjacency_()
    {
    }

    explicit Graph(size_t vertex_count)
        : Graph()
    {
        resize(vertex_count);
    }

    Graph(size_t rows, size_t columns)
        : Graph()
    {
        resize_grid(rows, columns);
    }

    size_t size() const
    {
        return vertex_names_.size();
    }

    bool empty() const
    {
        return size() == 0;
    }

    bool has_vertex(const std::string &name) const
    {
        for (size_t i = 0; i < size(); ++i)
        {
            if (vertex_names_.get(i) == name)
                return true;
        }
        return false;
    }

    size_t get_vertex_index(const std::string &name) const
    {
        for (size_t i = 0; i < size(); ++i)
        {
            if (vertex_names_.get(i) == name)
                return i;
        }
        throw std::out_of_range("Vertex does not exist: " + name);
    }

    std::string get_vertex_name(size_t index) const
    {
        return vertex_names_.get(index);
    }

    void add_vertex(const std::string &name, VertexMark mark = VertexMark())
    {
        if (name.empty())
            throw std::invalid_argument("Vertex name cannot be empty");
        if (has_vertex(name))
            throw std::invalid_argument("Vertex already exists: " + name);

        const size_t old_size = size();
        Vector<std::string> new_names = vertex_names_;
        Vector<VertexMark> new_vertex_marks = vertex_marks_;
        Vector<Vector<Edge>> new_adjacency = adjacency_;

        new_names.resize(old_size + 1);
        new_names.set(old_size, name);
        new_vertex_marks.resize(old_size + 1);
        new_vertex_marks.set(old_size, std::move(mark));
        new_adjacency.resize(old_size + 1);

        for (size_t i = 0; i < old_size; ++i)
        {
            Vector<Edge> row = new_adjacency.get(i);
            row.resize(old_size + 1);
            new_adjacency.set(i, std::move(row));
        }

        Vector<Edge> new_row;
        new_row.resize(old_size + 1);
        new_adjacency.set(old_size, std::move(new_row));

        vertex_names_ = std::move(new_names);
        vertex_marks_ = std::move(new_vertex_marks);
        adjacency_ = std::move(new_adjacency);
    }

    void remove_vertex(const std::string &name)
    {
        const size_t removed_index = get_vertex_index(name);
        const size_t old_size = size();
        const size_t new_size = old_size - 1;

        Vector<std::string> new_names;
        Vector<VertexMark> new_vertex_marks;
        Vector<Vector<Edge>> new_adjacency;
        new_names.resize(new_size);
        new_vertex_marks.resize(new_size);
        new_adjacency.resize(new_size);

        size_t new_i = 0;
        for (size_t old_i = 0; old_i < old_size; ++old_i)
        {
            if (old_i == removed_index)
                continue;

            new_names.set(new_i, vertex_names_.get(old_i));
            new_vertex_marks.set(new_i, vertex_marks_.get(old_i));

            Vector<Edge> old_row = adjacency_.get(old_i);
            Vector<Edge> new_row;
            new_row.resize(new_size);

            size_t new_j = 0;
            for (size_t old_j = 0; old_j < old_size; ++old_j)
            {
                if (old_j == removed_index)
                    continue;
                new_row.set(new_j, old_row.get(old_j));
                ++new_j;
            }

            new_adjacency.set(new_i, std::move(new_row));
            ++new_i;
        }

        vertex_names_ = std::move(new_names);
        vertex_marks_ = std::move(new_vertex_marks);
        adjacency_ = std::move(new_adjacency);
    }

    void resize(size_t vertex_count)
    {
        while (size() > vertex_count)
            remove_vertex(vertex_names_.get(size() - 1));

        while (size() < vertex_count)
        {
            const size_t candidate = size();
            size_t suffix = 0;
            std::string name = std::to_string(candidate);
            while (has_vertex(name))
                name = std::to_string(candidate) + "_" + std::to_string(suffix++);
            add_vertex(name);
        }
    }

    void resize_grid(size_t rows, size_t columns)
    {
        if (columns != 0 && rows > std::numeric_limits<size_t>::max() / columns)
            throw std::length_error("Grid dimensions are too large");

        Graph new_graph;
        for (size_t row = 0; row < rows; ++row)
        {
            for (size_t column = 0; column < columns; ++column)
                new_graph.add_vertex(std::to_string(row) + "_" + std::to_string(column));
        }
        *this = std::move(new_graph);
    }

    void add_edge(const std::string &from, const std::string &to, EdgeMark mark)
    {
        const size_t from_index = get_vertex_index(from);
        const size_t to_index = get_vertex_index(to);
        set_edge(from_index, to_index, std::move(mark));
    }

    void remove_edge(const std::string &from, const std::string &to)
    {
        const size_t from_index = get_vertex_index(from);
        const size_t to_index = get_vertex_index(to);
        Vector<Edge> row = adjacency_.get(from_index);
        Edge edge = row.get(to_index);
        edge.exists = false;
        row.set(to_index, std::move(edge));
        adjacency_.set(from_index, std::move(row));
    }

    bool has_edge(const std::string &from, const std::string &to) const
    {
        return has_edge(get_vertex_index(from), get_vertex_index(to));
    }

    bool has_edge(size_t from_index, size_t to_index) const
    {
        return adjacency_.get(from_index).get(to_index).exists;
    }

    void set_edge_mark(const std::string &from, const std::string &to, EdgeMark mark)
    {
        const size_t from_index = get_vertex_index(from);
        const size_t to_index = get_vertex_index(to);
        if (!has_edge(from_index, to_index))
            throw std::out_of_range("Edge does not exist");
        set_edge(from_index, to_index, std::move(mark));
    }

    EdgeMark get_edge_mark(const std::string &from, const std::string &to) const
    {
        return get_edge_mark(get_vertex_index(from), get_vertex_index(to));
    }

    EdgeMark get_edge_mark(size_t from_index, size_t to_index) const
    {
        Edge edge = adjacency_.get(from_index).get(to_index);
        if (!edge.exists)
            throw std::out_of_range("Edge does not exist");
        return edge.mark;
    }

    void set_vertex_mark(const std::string &name, VertexMark mark)
    {
        vertex_marks_.set(get_vertex_index(name), std::move(mark));
    }

    VertexMark get_vertex_mark(const std::string &name) const
    {
        return vertex_marks_.get(get_vertex_index(name));
    }

    Vector<VertexMark> get_vertex_marks() const
    {
        return vertex_marks_;
    }

    NeighborIterator begin_neighbors(const std::string &vertex) const
    {
        return NeighborIterator(this, get_vertex_index(vertex), 0);
    }

    NeighborIterator end_neighbors(const std::string &vertex) const
    {
        return NeighborIterator(this, get_vertex_index(vertex), size());
    }

    void read(std::istream &input)
    {
        size_t vertex_count = 0;
        size_t edge_count = 0;
        if (!(input >> vertex_count >> edge_count))
            throw std::runtime_error("Invalid graph header");

        Graph new_graph;
        for (size_t i = 0; i < vertex_count; ++i)
        {
            std::string name;
            VertexMark mark{};
            if (!(input >> name >> mark))
                throw std::runtime_error("Invalid vertex data");
            new_graph.add_vertex(name, std::move(mark));
        }

        for (size_t i = 0; i < edge_count; ++i)
        {
            std::string from;
            std::string to;
            EdgeMark mark{};
            if (!(input >> from >> to >> mark))
                throw std::runtime_error("Invalid edge data");
            new_graph.add_edge(from, to, std::move(mark));
        }

        *this = std::move(new_graph);
    }

    friend std::istream &operator>>(std::istream &input, Graph &graph)
    {
        graph.read(input);
        return input;
    }

private:
    Vector<std::string> vertex_names_;
    Vector<VertexMark> vertex_marks_;
    Vector<Vector<Edge>> adjacency_;

    void set_edge(size_t from_index, size_t to_index, EdgeMark mark)
    {
        Vector<Edge> row = adjacency_.get(from_index);
        Edge edge = row.get(to_index);
        edge.exists = true;
        edge.mark = std::move(mark);
        row.set(to_index, std::move(edge));
        adjacency_.set(from_index, std::move(row));
    }
};

#endif
