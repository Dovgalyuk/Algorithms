#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include "vector.h"

#include <cstddef>
#include <istream>
#include <limits>
#include <optional>
#include <stdexcept>

template <typename EdgeLabel, typename VertexLabel>
class Graph
{
public:
    explicit Graph(std::size_t count = 0)
    {
        if (count != 0 && count > std::numeric_limits<std::size_t>::max() / count)
        {
            throw std::length_error("Adjacency matrix is too large");
        }
        labels_.resize(count);
        edges_.resize(count * count);
    }

    std::size_t size() const
    {
        return labels_.size();
    }

    std::size_t add_vertex(const VertexLabel &label)
    {
        const std::size_t count = size();
        Graph resized(count + 1);
        for (std::size_t from = 0; from < count; ++from)
        {
            resized.set_vertex_label(from, vertex_label(from));
            for (std::size_t to = 0; to < count; ++to)
            {
                resized.edges_.set(from * (count + 1) + to, edges_.get(from * count + to));
            }
        }
        resized.set_vertex_label(count, label);
        swap(resized);
        return count;
    }

    // После удаления номера следующих вершин уменьшаются на один.
    void remove_vertex(std::size_t vertex)
    {
        check_vertex(vertex);
        Graph resized(size() - 1);
        for (std::size_t from = 0; from < resized.size(); ++from)
        {
            const std::size_t old_from = from < vertex ? from : from + 1;
            resized.set_vertex_label(from, vertex_label(old_from));
            for (std::size_t to = 0; to < resized.size(); ++to)
            {
                const std::size_t old_to = to < vertex ? to : to + 1;
                resized.edges_.set(from * resized.size() + to,
                                   edges_.get(old_from * size() + old_to));
            }
        }
        swap(resized);
    }

    void add_edge(std::size_t from, std::size_t to, const EdgeLabel &label)
    {
        edges_.set(edge_index(from, to), label);
    }

    void remove_edge(std::size_t from, std::size_t to)
    {
        edges_.set(edge_index(from, to), std::nullopt);
    }

    bool has_edge(std::size_t from, std::size_t to) const
    {
        return edges_.get(edge_index(from, to)).has_value();
    }

    void set_edge_label(std::size_t from, std::size_t to, const EdgeLabel &label)
    {
        if (!has_edge(from, to))
        {
            throw std::logic_error("Edge does not exist");
        }
        add_edge(from, to, label);
    }

    EdgeLabel edge_label(std::size_t from, std::size_t to) const
    {
        return edges_.get(edge_index(from, to)).value();
    }

    void set_vertex_label(std::size_t vertex, const VertexLabel &label)
    {
        labels_.set(vertex, label);
    }

    VertexLabel vertex_label(std::size_t vertex) const
    {
        return labels_.get(vertex);
    }

    Vector<VertexLabel> vertex_labels() const
    {
        return labels_;
    }

    struct NeighborIterator
    {
        bool valid() const
        {
            return to_ < graph_->size();
        }

        std::size_t vertex() const
        {
            return to_;
        }

        void advance()
        {
            ++to_;
            skip_missing_edges();
        }

    private:
        friend class Graph;
        const Graph *graph_;
        std::size_t from_;
        std::size_t to_ = 0;

        NeighborIterator(const Graph *graph, std::size_t from)
            : graph_(graph), from_(from)
        {
            skip_missing_edges();
        }

        void skip_missing_edges()
        {
            while (valid() && !graph_->has_edge(from_, to_))
            {
                ++to_;
            }
        }
    };

    // Итератор по исходящим рёбрам. Вызывай vertex() и advance(), пока valid() истинно.
    NeighborIterator neighbors(std::size_t vertex) const
    {
        check_vertex(vertex);
        return NeighborIterator(this, vertex);
    }

    // Формат: N M, далее N пометок вершин и M троек «откуда куда пометка_ребра».
    // При ошибке выставляет failbit и сохраняет прежний граф.
    std::istream &read(std::istream &input)
    {
        int count = 0;
        int edge_count = 0;
        if (!(input >> count >> edge_count) || count < 0 || edge_count < 0)
        {
            input.setstate(std::ios::failbit);
            return input;
        }

        Graph loaded(static_cast<std::size_t>(count));
        for (std::size_t vertex = 0; vertex < loaded.size(); ++vertex)
        {
            VertexLabel label{};
            if (!(input >> label) || loaded.find_vertex(label, vertex) != vertex)
            {
                input.setstate(std::ios::failbit);
                return input;
            }
            loaded.set_vertex_label(vertex, label);
        }

        for (int i = 0; i < edge_count; ++i)
        {
            VertexLabel from_label{};
            VertexLabel to_label{};
            EdgeLabel label{};
            if (!(input >> from_label >> to_label >> label))
            {
                return input;
            }
            const std::size_t from = loaded.find_vertex(from_label, loaded.size());
            const std::size_t to = loaded.find_vertex(to_label, loaded.size());
            if (from == loaded.size() || to == loaded.size() || loaded.has_edge(from, to))
            {
                input.setstate(std::ios::failbit);
                return input;
            }
            loaded.add_edge(from, to, label);
        }

        swap(loaded);
        return input;
    }

private:
    Vector<VertexLabel> labels_;
    // Строка матрицы — начало ребра, столбец — конец. Пустая ячейка означает отсутствие ребра.
    Vector<std::optional<EdgeLabel>> edges_;

    void check_vertex(std::size_t vertex) const
    {
        if (vertex >= size())
        {
            throw std::out_of_range("Vertex index is out of range");
        }
    }

    std::size_t edge_index(std::size_t from, std::size_t to) const
    {
        check_vertex(from);
        check_vertex(to);
        return from * size() + to;
    }

    std::size_t find_vertex(const VertexLabel &label, std::size_t limit) const
    {
        for (std::size_t vertex = 0; vertex < limit; ++vertex)
        {
            if (vertex_label(vertex) == label)
            {
                return vertex;
            }
        }
        return limit;
    }

    void swap(Graph &other) noexcept
    {
        labels_.swap(other.labels_);
        edges_.swap(other.edges_);
    }
};

#endif
