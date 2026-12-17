#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include "../LibraryCPPTemplate/list.h"
#include "../LibraryCPPTemplate/vector.h"
#include <string>
#include <unordered_map>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <cstddef>

using namespace std;

struct GraphException : runtime_error {
    explicit GraphException(const string& msg) : runtime_error(msg) {}
};

template <typename VertexLabel = string, typename EdgeLabel = double>
class Graph {
public:
    struct Edge {
        string    to;
        EdgeLabel label;
        bool operator==(const Edge& o) const { return to == o.to && label == o.label; }
    };

    Graph() = default;
    explicit Graph(size_t n) { resize(n); }

    void addVertex(const string& name, const VertexLabel& label = VertexLabel{}) {
        if (vertexLabels_.count(name))
            throw GraphException("Vertex already exists: " + name);
        vertexLabels_[name] = label;
        adjacency_[name];
        order_.push_back(name);
    }

    void removeVertex(const string& name) {
        checkVertex_(name);

        auto* lst = &adjacency_[name];
        while (lst->first()) lst->erase_first();
        adjacency_.erase(name);
        vertexLabels_.erase(name);

        for (auto& kv : adjacency_) {
            auto& lst2 = kv.second;
            auto* it = lst2.first();
            while (it) {
                if (it->data().to == name) it = lst2.erase_next(it->prev());
                else                       it = it->next();
            }
        }

        for (size_t i = 0; i < order_.size(); ++i)
            if (order_.get(i) == name) { removeAt_(i); break; }
    }

    void resize(size_t newSize) {
        size_t cur = order_.size();
        if (newSize < cur)
            while (order_.size() > newSize) removeVertex(order_.get(order_.size() - 1));
        else
            for (size_t i = cur; i < newSize; ++i)
                addVertex("v" + to_string(i));
    }

    bool hasVertex(const string& name) const { return vertexLabels_.count(name) > 0; }
    size_t vertexCount() const { return order_.size(); }
    const Vector<string>& vertexNames() const { return order_; }

    void addEdge(const string& from, const string& to,
                 const EdgeLabel& label = EdgeLabel{}) {
        checkVertex_(from);
        checkVertex_(to);
        auto& lst = adjacency_[from];
        for (auto* it = lst.first(); it; it = it->next())
            if (it->data().to == to) return;
        lst.insert_after(lst.last(), Edge{to, label});
    }

    void removeEdge(const string& from, const string& to) {
        checkVertex_(from);
        checkVertex_(to);
        auto& lst = adjacency_[from];
        for (auto* it = lst.first(); it; it = it->next())
            if (it->data().to == to) { lst.erase_next(it->prev()); return; }
        throw GraphException("Edge not found: " + from + " -> " + to);
    }

    bool hasEdge(const string& from, const string& to) const {
        if (!hasVertex(from) || !hasVertex(to)) return false;
        const auto& lst = adjacency_.at(from);
        for (auto* it = lst.first(); it; it = it->next())
            if (it->data().to == to) return true;
        return false;
    }

    void setVertexLabel(const string& name, const VertexLabel& label) {
        checkVertex_(name);
        vertexLabels_[name] = label;
    }
    VertexLabel getVertexLabel(const string& name) const {
        checkVertex_(name);
        return vertexLabels_.at(name);
    }

    void setEdgeLabel(const string& from, const string& to,
        const EdgeLabel& label) {
        checkVertex_(from);
        checkVertex_(to);
        auto& lst = adjacency_[from];
        for (auto* it = lst.first(); it; it = it->next())
            if (it->data().to == to) {
                removeEdge(from, to);
                addEdge(from, to, label);
                return;
            }
        throw GraphException("Edge not found: " + from + " -> " + to);
    }

    EdgeLabel getEdgeLabel(const string& from, const string& to) const {
        checkVertex_(from);
        checkVertex_(to);
        const auto& lst = adjacency_.at(from);
        for (auto* it = lst.first(); it; it = it->next())
            if (it->data().to == to) return it->data().label;
        throw GraphException("Edge not found: " + from + " -> " + to);
    }

    Vector<VertexLabel> getAllVertexLabels() const {
        Vector<VertexLabel> res;
        res.resize(order_.size());
        for (size_t i = 0; i < order_.size(); ++i)
            res.set(i, vertexLabels_.at(order_.get(i)));
        return res;
    }

    const List<Edge>& neighbors(const string& name) const {
        checkVertex_(name);
        return adjacency_.at(name);
    }

    Vector<Vector<EdgeLabel>> adjacencyMatrix() const {
        const size_t n = order_.size();

        Vector<Vector<EdgeLabel>> m;
        m.resize(n);
        for (size_t i = 0; i < n; ++i) {
            Vector<EdgeLabel> row;
            row.resize(n);
            m.set(i, row);
        }

        unordered_map<string, size_t> idx;
        for (size_t i = 0; i < n; ++i) idx[order_.get(i)] = i;

        for (size_t i = 0; i < n; ++i) {
            const auto& name = order_.get(i);
            const auto& lst  = adjacency_.at(name);
            for (auto* it = lst.first(); it; it = it->next()) {
                size_t j = idx.at(it->data().to);
                m.get(i).set(j, it->data().label);
            }
        }
        return m;
    }

    void readFrom(istream& in) {
        *this = Graph{};
        size_t n;
        if (!(in >> n)) throw GraphException("Failed to read vertex count");
        for (size_t i = 0; i < n; ++i) {
            string name;
            VertexLabel label;
            if (!(in >> name >> label)) throw GraphException("Failed to read vertex");
            addVertex(name, label);
        }
        size_t m;
        if (!(in >> m)) throw GraphException("Failed to read edge count");
        for (size_t i = 0; i < m; ++i) {
            string from, to;
            EdgeLabel label;
            if (!(in >> from >> to >> label)) throw GraphException("Failed to read edge");
            addEdge(from, to, label);
        }
    }

    void writeTo(ostream& out) const {
        out << order_.size() << "\n";
        for (size_t i = 0; i < order_.size(); ++i)
            out << order_.get(i) << " " << vertexLabels_.at(order_.get(i)) << "\n";
        size_t m = 0;
        for (size_t i = 0; i < order_.size(); ++i) {
            const auto& lst = adjacency_.at(order_.get(i));
            for (auto* it = lst.first(); it; it = it->next()) ++m;
        }
        out << m << "\n";
        for (size_t i = 0; i < order_.size(); ++i) {
            const auto& name = order_.get(i);
            const auto& lst  = adjacency_.at(name);
            for (auto* it = lst.first(); it; it = it->next())
                out << name << " " << it->data().to << " " << it->data().label << "\n";
        }
    }

private:
    unordered_map<string, VertexLabel> vertexLabels_;
    unordered_map<string, List<Edge>>  adjacency_;
    Vector<string>                     order_;

    void checkVertex_(const string& name) const {
        if (!vertexLabels_.count(name))
            throw GraphException("Vertex not found: " + name);
    }

    void removeAt_(size_t idx) {
        size_t n = order_.size();
        for (size_t i = idx; i + 1 < n; ++i) order_.set(i, order_.get(i + 1));
        order_.resize(n - 1);
    }
};

#endif