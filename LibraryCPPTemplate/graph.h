#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <ios>
#include <istream>
#include <stdexcept>

#include "list.h"
#include "vector.h"

template <typename VertexLabel, typename EdgeLabel>
class Graph
{
private:
    struct Edge
    {
        size_t to;
        EdgeLabel label;

        Edge() : to(0), label() {}
        Edge(size_t target, const EdgeLabel &edgeLabel) : to(target), label(edgeLabel) {}
    };

public:
    static const size_t npos = static_cast<size_t>(-1);

    // итератор для перебора всех исходящих соседей заданной вершины
    struct NeighborIterator
    {
    public:
        explicit NeighborIterator(const typename List<Edge>::Item *item = nullptr)
            : current_(item)
        {
        }

        bool hasNext() const
        {
            return current_ != nullptr;
        }

        void next()
        {
            if (current_)
            {
                current_ = current_->next();
            }
        }

        size_t vertex() const
        {
            if (!current_)
            {
                throw std::out_of_range("NeighborIterator is out of range");
            }
            return current_->data().to;
        }

        EdgeLabel edgeLabel() const
        {
            if (!current_)
            {
                throw std::out_of_range("NeighborIterator is out of range");
            }
            return current_->data().label;
        }

        NeighborIterator &operator++()
        {
            next();
            return *this;
        }

        size_t operator*() const
        {
            return vertex();
        }

        bool operator==(const NeighborIterator &other) const
        {
            return current_ == other.current_;
        }

        bool operator!=(const NeighborIterator &other) const
        {
            return current_ != other.current_;
        }

    private:
        const typename List<Edge>::Item *current_;
    };

    // создаёт ориентированный граф с заданным количеством вершин
    explicit Graph(size_t vertexCount = 0)
    {
        labels_.resize(vertexCount);
        adj_.resize(vertexCount);
        for (size_t i = 0; i < vertexCount; ++i)
        {
            adj_.set(i, new List<Edge>());
        }
    }

    // создаёт ориентированный граф-сетку размером rows x cols с двусторонними рёбрами к соседям
    Graph(size_t rows, size_t cols) : Graph(rows * cols)
    {
        for (size_t r = 0; r < rows; ++r)
        {
            for (size_t c = 0; c < cols; ++c)
            {
                size_t v = r * cols + c;
                if (c + 1 < cols)
                {
                    addEdge(v, v + 1);
                    addEdge(v + 1, v);
                }
                if (r + 1 < rows)
                {
                    addEdge(v, v + cols);
                    addEdge(v + cols, v);
                }
            }
        }
    }

    // конструктор копирования
    Graph(const Graph &other)
    {
        copyFrom(other);
    }

    // оператор присваивания
    Graph &operator=(const Graph &other)
    {
        if (this != &other)
        {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    // деструктор
    ~Graph()
    {
        clear();
    }

    // возвращает текущее количество вершин
    size_t vertexCount() const
    {
        return labels_.size();
    }

    // добавляет новую вершину с необязательной пометкой и возвращает её индекс
    size_t addVertex(const VertexLabel &label = VertexLabel())
    {
        size_t index = labels_.size();
        labels_.resize(index + 1);
        labels_.set(index, label);
        adj_.resize(index + 1);
        adj_.set(index, new List<Edge>());
        return index;
    }

    // удаляет указанную вершину и все инцидентные ей рёбра
    void removeVertex(size_t vertex)
    {
        checkVertex(vertex);

        delete adj_.get(vertex);
        adj_.set(vertex, nullptr);

        size_t n = labels_.size();
        for (size_t u = 0; u < n; ++u)
        {
            if (u == vertex)
            {
                continue;
            }
            List<Edge> *list = adj_.get(u);
            typename List<Edge>::Item *prev = nullptr;
            typename List<Edge>::Item *cur = list->first();
            while (cur)
            {
                Edge e = cur->data();
                if (e.to == vertex)
                {
                    cur = list->erase_next(prev);
                }
                else
                {
                    if (e.to > vertex)
                    {
                        e.to -= 1;
                        cur->setData(e);
                    }
                    prev = cur;
                    cur = cur->next();
                }
            }
        }

        for (size_t i = vertex; i + 1 < n; ++i)
        {
            labels_.set(i, labels_.get(i + 1));
            adj_.set(i, adj_.get(i + 1));
        }
        labels_.resize(n - 1);
        adj_.resize(n - 1);
    }

    // находит первую вершину с заданной пометкой или возвращает npos, если не найдена
    size_t findVertex(const VertexLabel &label) const
    {
        for (size_t i = 0; i < labels_.size(); ++i)
        {
            if (labels_.get(i) == label)
            {
                return i;
            }
        }
        return npos;
    }

    // добавляет ориентированное ребро from -> to с необязательной пометкой (обновляет пометку, если ребро уже существует)
    void addEdge(size_t from, size_t to, const EdgeLabel &label = EdgeLabel())
    {
        checkVertex(from);
        checkVertex(to);

        typename List<Edge>::Item *existing = findEdgeItem(from, to);
        if (existing)
        {
            Edge e = existing->data();
            e.label = label;
            existing->setData(e);
            return;
        }
        adj_.get(from)->insert(Edge(to, label));
    }

    // удаляет ориентированное ребро from -> to, если оно существует
    void removeEdge(size_t from, size_t to)
    {
        checkVertex(from);
        checkVertex(to);

        List<Edge> *list = adj_.get(from);
        typename List<Edge>::Item *prev = nullptr;
        typename List<Edge>::Item *cur = list->first();
        while (cur)
        {
            if (cur->data().to == to)
            {
                list->erase_next(prev);
                return;
            }
            prev = cur;
            cur = cur->next();
        }
    }

    // проверяет, существует ли ориентированное ребро from -> to
    bool hasEdge(size_t from, size_t to) const
    {
        if (from >= labels_.size() || to >= labels_.size())
        {
            return false;
        }
        return findEdgeItem(from, to) != nullptr;
    }

    // задаёт пометку для существующего ориентированного ребра from -> to
    void setEdgeLabel(size_t from, size_t to, const EdgeLabel &label)
    {
        checkVertex(from);
        checkVertex(to);

        typename List<Edge>::Item *item = findEdgeItem(from, to);
        if (!item)
        {
            throw std::out_of_range("Edge does not exist");
        }
        Edge e = item->data();
        e.label = label;
        item->setData(e);
    }

    // возвращает пометку существующего ориентированного ребра from -> to
    EdgeLabel getEdgeLabel(size_t from, size_t to) const
    {
        checkVertex(from);
        checkVertex(to);

        const typename List<Edge>::Item *item = findEdgeItem(from, to);
        if (!item)
        {
            throw std::out_of_range("Edge does not exist");
        }
        return item->data().label;
    }

    // задаёт пометку вершины
    void setVertexLabel(size_t vertex, const VertexLabel &label)
    {
        checkVertex(vertex);
        labels_.set(vertex, label);
    }

    // возвращает пометку вершины
    VertexLabel getVertexLabel(size_t vertex) const
    {
        checkVertex(vertex);
        return labels_.get(vertex);
    }

    // возвращает пометки всех вершин в виде вектора
    Vector<VertexLabel> getVertexLabels() const
    {
        return labels_;
    }

    // читает граф из потока ввода:
    // формат:
    //   количество_вершин
    //   метка_0 ... метка_{количество_вершин-1} (уникальные пометки)
    //   количество_рёбер
    //   метка_откуда_0 метка_куда_0 пометка_ребра_0
    //   ...
    std::istream &read(std::istream &in)
    {
        size_t n = 0;
        if (!(in >> n))
        {
            return in;
        }

        Graph tmp(n);
        for (size_t i = 0; i < n; ++i)
        {
            VertexLabel vLabel;
            if (!(in >> vLabel))
            {
                return in;
            }
            for (size_t j = 0; j < i; ++j)
            {
                if (tmp.labels_.get(j) == vLabel)
                {
                    in.setstate(std::ios::failbit);
                    return in;
                }
            }
            tmp.labels_.set(i, vLabel);
        }

        size_t m = 0;
        if (!(in >> m))
        {
            return in;
        }

        for (size_t i = 0; i < m; ++i)
        {
            VertexLabel fromLabel;
            VertexLabel toLabel;
            EdgeLabel eLabel;
            if (!(in >> fromLabel >> toLabel >> eLabel))
            {
                return in;
            }
            size_t fromIdx = tmp.findVertex(fromLabel);
            size_t toIdx = tmp.findVertex(toLabel);
            if (fromIdx == npos || toIdx == npos)
            {
                in.setstate(std::ios::failbit);
                return in;
            }
            tmp.addEdge(fromIdx, toIdx, eLabel);
        }

        *this = tmp;
        return in;
    }

    // возвращает итератор на первого исходящего соседа вершины
    NeighborIterator neighborsBegin(size_t vertex) const
    {
        checkVertex(vertex);
        return NeighborIterator(adj_.get(vertex)->first());
    }

    // возвращает конечный итератор для исходящих соседей вершины
    NeighborIterator neighborsEnd(size_t vertex) const
    {
        checkVertex(vertex);
        return NeighborIterator(nullptr);
    }

private:
    void checkVertex(size_t vertex) const
    {
        if (vertex >= labels_.size())
        {
            throw std::out_of_range("Vertex index out of range");
        }
    }

    typename List<Edge>::Item *findEdgeItem(size_t from, size_t to)
    {
        List<Edge> *list = adj_.get(from);
        for (typename List<Edge>::Item *cur = list->first(); cur != nullptr; cur = cur->next())
        {
            if (cur->data().to == to)
            {
                return cur;
            }
        }
        return nullptr;
    }

    const typename List<Edge>::Item *findEdgeItem(size_t from, size_t to) const
    {
        const List<Edge> *list = adj_.get(from);
        for (const typename List<Edge>::Item *cur = list->first(); cur != nullptr; cur = cur->next())
        {
            if (cur->data().to == to)
            {
                return cur;
            }
        }
        return nullptr;
    }

    void clear()
    {
        for (size_t i = 0; i < adj_.size(); ++i)
        {
            delete adj_.get(i);
            adj_.set(i, nullptr);
        }
        labels_.resize(0);
        adj_.resize(0);
    }

    void copyFrom(const Graph &other)
    {
        size_t n = other.labels_.size();
        labels_ = other.labels_;
        adj_.resize(n);
        for (size_t i = 0; i < n; ++i)
        {
            adj_.set(i, new List<Edge>(*other.adj_.get(i)));
        }
    }

    Vector<VertexLabel> labels_;
    Vector<List<Edge> *> adj_;
};

#endif
