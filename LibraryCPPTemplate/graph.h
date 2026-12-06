#pragma once

#include <cstddef>
#include <ios>
#include <istream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include "vector.h"

template <class E, class V>
class Graph
{
    struct Cell
    {
        bool ok = false;
        E label = E();
    };

public:
    class NeighborIterator
    {
    public:
        NeighborIterator(const Graph* g, size_t from, size_t cur)
            : g_(g), from_(from), cur_(cur)
        {
            skip();
        }

        size_t operator*() const
        {
            return cur_;
        }

        NeighborIterator& operator++()
        {
            ++cur_;
            skip();
            return *this;
        }

        bool operator!=(const NeighborIterator& other) const
        {
            return cur_ != other.cur_;
        }

        std::string name() const
        {
            return g_->names_.get(cur_);
        }

        E edgeLabel() const
        {
            return g_->at(from_, cur_).label;
        }

    private:
        void skip()
        {
            while (cur_ < g_->size() && !g_->at(from_, cur_).ok)
            {
                ++cur_;
            }
        }

        const Graph* g_;
        size_t from_;
        size_t cur_;
    };

    struct NeighborRange
    {
        const Graph* g;
        size_t v;

        NeighborIterator begin() const
        {
            return NeighborIterator(g, v, 0);
        }

        NeighborIterator end() const
        {
            return NeighborIterator(g, v, g->size());
        }
    };

    explicit Graph(size_t n = 0)
    {
        for (size_t i = 0; i < n; ++i)
        {
            pushName(std::to_string(i));
        }
        allocMatrix();
    }

    Graph(size_t rows, size_t cols)
    {
        for (size_t r = 0; r < rows; ++r)
        {
            for (size_t c = 0; c < cols; ++c)
            {
                pushName(std::to_string(r) + "," + std::to_string(c));
            }
        }
        allocMatrix();

        for (size_t v = 0; v < rows * cols; ++v)
        {
            if ((v + 1) % cols != 0)
            {
                set(v, v + 1);
                set(v + 1, v);
            }
            if (v + cols < rows * cols)
            {
                set(v, v + cols);
                set(v + cols, v);
            }
        }
    }

    size_t size() const
    {
        return names_.size();
    }

    bool hasVertex(const std::string& name) const
    {
        return idx_.count(name) != 0;
    }

    size_t indexOf(const std::string& name) const
    {
        auto it = idx_.find(name);
        if (it == idx_.end())
        {
            throw std::out_of_range("no vertex: " + name);
        }
        return it->second;
    }

    std::string nameOf(size_t index) const
    {
        return names_.get(index);
    }

    void addVertex(const std::string& name, const V& label = V())
    {
        size_t oldSize = size();
        Vector<Cell> oldMatrix = m_;

        pushName(name, label);
        allocMatrix();

        for (size_t i = 0; i < oldSize; ++i)
        {
            for (size_t j = 0; j < oldSize; ++j)
            {
                m_.set(i * (oldSize + 1) + j, oldMatrix.get(i * oldSize + j));
            }
        }
    }

    void removeVertex(const std::string& name)
    {
        size_t removed = indexOf(name);
        size_t oldSize = size();

        Graph result;
        for (size_t i = 0; i < oldSize; ++i)
        {
            if (i != removed)
            {
                result.pushName(names_.get(i), labels_.get(i));
            }
        }
        result.allocMatrix();

        for (size_t i = 0; i < oldSize; ++i)
        {
            if (i == removed)
            {
                continue;
            }
            for (size_t j = 0; j < oldSize; ++j)
            {
                if (j == removed)
                {
                    continue;
                }
                size_t newI = (i < removed) ? i : i - 1;
                size_t newJ = (j < removed) ? j : j - 1;
                result.m_.set(newI * (oldSize - 1) + newJ,
                    m_.get(i * oldSize + j));
            }
        }

        std::swap(*this, result);
    }

    void addEdge(const std::string& from, const std::string& to,
        const E& label = E())
    {
        set(indexOf(from), indexOf(to), label);
    }

    void removeEdge(const std::string& from, const std::string& to)
    {
        m_.set(indexOf(from) * size() + indexOf(to), Cell());
    }

    bool hasEdge(const std::string& from, const std::string& to) const
    {
        return at(indexOf(from), indexOf(to)).ok;
    }

    void setEdgeLabel(const std::string& from, const std::string& to,
        const E& label)
    {
        checkEdge(from, to);
        set(indexOf(from), indexOf(to), label);
    }

    E getEdgeLabel(const std::string& from, const std::string& to) const
    {
        checkEdge(from, to);
        return at(indexOf(from), indexOf(to)).label;
    }

    void setVertexLabel(const std::string& name, const V& label)
    {
        labels_.set(indexOf(name), label);
    }

    V getVertexLabel(const std::string& name) const
    {
        return labels_.get(indexOf(name));
    }

    Vector<V> getVertexLabels() const
    {
        return labels_;
    }

    NeighborRange neighbors(const std::string& name) const
    {
        return NeighborRange{ this, indexOf(name) };
    }

    NeighborRange neighbors(size_t vertex) const
    {
        return NeighborRange{ this, vertex };
    }

    void read(std::istream& in)
    {
        *this = Graph();

        size_t n = 0;
        size_t m = 0;
        if (!(in >> n >> m))
        {
            throw std::runtime_error("bad graph header");
        }

        for (size_t i = 0; i < n; ++i)
        {
            std::string name;
            if (!(in >> name))
            {
                throw std::runtime_error("bad vertex name");
            }
            pushName(name);
        }
        allocMatrix();

        for (size_t i = 0; i < m; ++i)
        {
            std::string from;
            std::string to;
            E label;
            if (!(in >> from >> to >> label))
            {
                throw std::runtime_error("bad edge");
            }
            addEdge(from, to, label);
        }
    }

    friend std::istream& operator>>(std::istream& in, Graph& g)
    {
        try
        {
            g.read(in);
        }
        catch (const std::exception&)
        {
            in.setstate(std::ios::failbit);
        }
        return in;
    }

private:

    void pushName(const std::string& name, const V& label = V())
    {
        if (hasVertex(name))
        {
            throw std::invalid_argument("vertex exists: " + name);
        }
        size_t k = size();

        names_.resize(k + 1);
        names_.set(k, name);

        labels_.resize(k + 1);
        labels_.set(k, label);

        idx_[name] = k;
    }

    void allocMatrix()
    {
        m_ = Vector<Cell>();
        m_.resize(size() * size());
    }

    Cell at(size_t i, size_t j) const
    {
        return m_.get(i * size() + j);
    }

    void set(size_t i, size_t j, const E& label = E())
    {
        Cell cell;
        cell.ok = true;
        cell.label = label;
        m_.set(i * size() + j, cell);
    }

    void checkEdge(const std::string& from, const std::string& to) const
    {
        if (!hasEdge(from, to))
        {
            throw std::logic_error("no such edge");
        }
    }

    Vector<std::string> names_;
    Vector<V> labels_;
    Vector<Cell> m_;
    std::map<std::string, size_t> idx_;
};