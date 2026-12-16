#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <ios>
#include <istream>
#include <iterator>
#include <map>
#include <optional>
#include <utility>

#include "vector.h"

using namespace std;

template <typename EdgeLabel, typename VertexLabel>
class Graph {
    using Row = Vector<optional<EdgeLabel>>;

   public:
    struct NeighborIterator {
        using iterator_category = forward_iterator_tag;
        using value_type = size_t;
        using difference_type = ptrdiff_t;
        using reference = size_t;
        using pointer = void;

        NeighborIterator() = default;

        NeighborIterator(const Row& row, size_t index) : row_(&row), index_(index) { SkipMissing(); }

        size_t operator*() const { return index_; }

        NeighborIterator& operator++() {
            ++index_;
            SkipMissing();
            return *this;
        }

        NeighborIterator operator++(int) {
            const NeighborIterator previous = *this;
            ++*this;
            return previous;
        }

        bool operator==(const NeighborIterator&) const = default;

       private:
        void SkipMissing() {
            while (index_ < row_->size() && !row_->get(index_)) {
                ++index_;
            }
        }

        const Row* row_ = nullptr;
        size_t index_ = 0;
    };

    struct Neighbors {
        const Row& row;

        NeighborIterator begin() const { return {row, 0}; }
        NeighborIterator end() const { return {row, row.size()}; }
    };

    explicit Graph(size_t count = 0) : labels_(count), matrix_(count) {
        for (size_t i = 0; i < count; ++i) {
            matrix_.get(i).resize(count);
        }
    }

    size_t size() const { return labels_.size(); }

    size_t AddVertex(VertexLabel label) {
        const size_t index = size();
        labels_.resize(index + 1);
        labels_.get(index) = std::move(label);
        matrix_.resize(size());
        for (size_t i = 0; i < size(); ++i) {
            matrix_.get(i).resize(size());
        }
        return index;
    }

    void RemoveVertex(size_t index) {
        labels_.Erase(index);
        matrix_.Erase(index);
        for (size_t i = 0; i < size(); ++i) {
            matrix_.get(i).Erase(index);
        }
    }

    const VertexLabel& vertex_label(size_t index) const { return labels_.get(index); }
    void set_vertex_label(size_t index, const VertexLabel& label) { labels_.set(index, label); }
    const Vector<VertexLabel>& vertex_labels() const { return labels_; }

    void AddEdge(size_t from, size_t to, const EdgeLabel& label) { matrix_.get(from).get(to) = label; }
    void RemoveEdge(size_t from, size_t to) { matrix_.get(from).get(to).reset(); }
    bool HasEdge(size_t from, size_t to) const { return matrix_.get(from).get(to).has_value(); }

    const EdgeLabel& edge_label(size_t from, size_t to) const { return matrix_.get(from).get(to).value(); }
    void set_edge_label(size_t from, size_t to, const EdgeLabel& label) { matrix_.get(from).get(to).value() = label; }

    Neighbors neighbors(size_t index) const { return {matrix_.get(index)}; }

    friend istream& operator>>(istream& input, Graph& graph) {
        int vertex_count = 0;
        int edge_count = 0;
        if (!(input >> vertex_count >> edge_count) || vertex_count < 0 || edge_count < 0) {
            input.setstate(ios::failbit);
            return input;
        }

        map<VertexLabel, size_t> indices;
        const size_t count = static_cast<size_t>(vertex_count);
        for (size_t i = 0; i < count; ++i) {
            VertexLabel label{};
            if (!(input >> label) || !indices.emplace(std::move(label), i).second) {
                input.setstate(ios::failbit);
                return input;
            }
        }

        Graph result(count);
        for (const auto& [label, index] : indices) {
            result.set_vertex_label(index, label);
        }
        for (int i = 0; i < edge_count; ++i) {
            VertexLabel from{};
            VertexLabel to{};
            EdgeLabel label{};
            if (!(input >> from >> to >> label) || !indices.contains(from) || !indices.contains(to)) {
                input.setstate(ios::failbit);
                return input;
            }
            const size_t source = indices.at(from);
            const size_t target = indices.at(to);
            if (result.HasEdge(source, target)) {
                input.setstate(ios::failbit);
                return input;
            }
            result.AddEdge(source, target, label);
        }
        graph = std::move(result);
        return input;
    }

   private:
    Vector<VertexLabel> labels_;
    Vector<Row> matrix_;
};

#endif
