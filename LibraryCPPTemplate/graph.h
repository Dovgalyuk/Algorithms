#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include "list.h"

template <typename VertexData, typename EdgeData>
class Graph
{
public:
    struct Edge
    {
        size_t to = 0;
        EdgeData data{};
    };

    struct Vertex
    {
        VertexData data{};
        List<Edge> edges;
    };

    class NeighborIterator
    {
    public:
        NeighborIterator(typename List<Edge>::Item *current = nullptr)
            : current_(current)
        {
        }

        bool has_next() const
        {
            return current_ != nullptr;
        }

        void next()
        {
            if (current_)
                current_ = current_->next();
        }

        NeighborIterator &operator++()
        {
            next();
            return *this;
        }

        bool operator==(const NeighborIterator &other) const
        {
            return current_ == other.current_;
        }

        bool operator!=(const NeighborIterator &other) const
        {
            return current_ != other.current_;
        }

        size_t to() const
        {
            return current_->data().to;
        }

        EdgeData &data()
        {
            return current_->data().data;
        }

        const EdgeData &data() const
        {
            return current_->data().data;
        }

    private:
        typename List<Edge>::Item *current_ = nullptr;
    };

    Graph() = default;

    explicit Graph(size_t vertex_count)
    {
        resize(vertex_count);
    }

    Graph(size_t rows, size_t cols, bool connect_grid_edges = false, EdgeData default_edge_data = EdgeData())
    {
        resize_grid(rows, cols, connect_grid_edges, default_edge_data);
    }

    void clear()
    {
        vertices.clear();
    }

    size_t vertex_count() const
    {
        return vertices.size();
    }

    bool has_vertex(size_t index) const
    {
        return index < vertices.size();
    }

    size_t add_vertex(const VertexData &data = VertexData())
    {
        vertices.emplace_back();
        vertices.back().data = data;
        return vertices.size() - 1;
    }

    void resize(size_t vertex_count)
    {
        clear();
        vertices.resize(vertex_count);
    }

    void resize_grid(size_t rows, size_t cols, bool connect = false, EdgeData d = EdgeData())
    {
        resize(rows * cols);

        if (connect)
        {
            for (size_t r = 0; r < rows; ++r)
            {
                for (size_t c = 0; c < cols; ++c)
                {
                    size_t from = r * cols + c;
                    if (r + 1 < rows) add_edge(from, (r + 1) * cols + c, d);
                    if (r > 0) add_edge(from, (r - 1) * cols + c, d);
                    if (c + 1 < cols) add_edge(from, r * cols + (c + 1), d);
                    if (c > 0) add_edge(from, r * cols + (c - 1), d);
                }
            }
        }
    }

    bool remove_vertex(size_t index)
    {
        if (!has_vertex(index))
            return false;

        for (size_t i = 0; i < vertices.size(); ++i)
        {
            if (i == index)
                continue;

            auto item = vertices[i].edges.first();
            while (item)
            {
                if (item->data().to == index)
                {
                    item = vertices[i].edges.erase(item);
                }
                else
                {
                    if (item->data().to > index)
                        --item->data().to;
                    item = item->next();
                }
            }
        }

        vertices.erase(vertices.begin() + static_cast<std::ptrdiff_t>(index));
        return true;
    }

    bool add_edge(size_t from, size_t to, const EdgeData &data = EdgeData())
    {
        if (!has_vertex(from) || !has_vertex(to))
            return false;

        for (auto item = vertices[from].edges.first(); item; item = item->next())
        {
            if (item->data().to == to)
            {
                item->data().data = data;
                return true;
            }
        }

        vertices[from].edges.insert(Edge{to, data});
        return true;
    }

    bool remove_edge(size_t from, size_t to)
    {
        if (!has_vertex(from) || !has_vertex(to))
            return false;

        for (auto item = vertices[from].edges.first(); item; item = item->next())
        {
            if (item->data().to == to)
            {
                vertices[from].edges.erase(item);
                return true;
            }
        }
        return false;
    }

    bool has_edge(size_t from, size_t to) const
    {
        if (!has_vertex(from) || !has_vertex(to))
            return false;

        for (auto item = vertices[from].edges.first(); item; item = item->next())
        {
            if (item->data().to == to)
                return true;
        }
        return false;
    }

    void set_edge_data(size_t from, size_t to, const EdgeData &data)
    {
        get_edge_data(from, to) = data;
    }

    EdgeData &get_edge_data(size_t from, size_t to)
    {
        if (!has_vertex(from) || !has_vertex(to))
            throw std::runtime_error("Vertex not found");

        for (auto item = vertices[from].edges.first(); item; item = item->next())
        {
            if (item->data().to == to)
                return item->data().data;
        }
        throw std::runtime_error("Edge not found");
    }

    const EdgeData &get_edge_data(size_t from, size_t to) const
    {
        if (!has_vertex(from) || !has_vertex(to))
            throw std::runtime_error("Vertex not found");

        for (auto item = vertices[from].edges.first(); item; item = item->next())
        {
            if (item->data().to == to)
                return item->data().data;
        }
        throw std::runtime_error("Edge not found");
    }

    void set_vertex_data(size_t index, const VertexData &data)
    {
        get_vertex_data(index) = data;
    }

    VertexData &get_vertex_data(size_t index)
    {
        if (!has_vertex(index))
            throw std::runtime_error("Vertex not found");
        return vertices[index].data;
    }

    const VertexData &get_vertex_data(size_t index) const
    {
        if (!has_vertex(index))
            throw std::runtime_error("Vertex not found");
        return vertices[index].data;
    }

    std::vector<VertexData> get_all_vertex_data() const
    {
        std::vector<VertexData> result;
        result.reserve(vertices.size());
        for (const auto &vertex : vertices)
            result.push_back(vertex.data);
        return result;
    }

    NeighborIterator get_neighbors(size_t index)
    {
        if (!has_vertex(index))
            return NeighborIterator(nullptr);
        return NeighborIterator(vertices[index].edges.first());
    }

    NeighborIterator get_neighbors(size_t index) const
    {
        if (!has_vertex(index))
            return NeighborIterator(nullptr);
        return NeighborIterator(const_cast<List<Edge> &>(vertices[index].edges).first());
    }

    void read(std::istream &in)
    {
        clear();
        size_t v_count = 0;
        if (!(in >> v_count))
            return;

        resize(v_count);

        size_t e_count = 0;
        if (!(in >> e_count))
            return;

        for (size_t i = 0; i < e_count; ++i)
        {
            size_t from = 0, to = 0;
            EdgeData d{};
            if (in >> from >> to >> d)
                add_edge(from, to, d);
        }
    }

private:
    std::vector<Vertex> vertices;
};

#endif
