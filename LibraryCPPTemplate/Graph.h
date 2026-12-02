#ifndef GRAPH_H
#define GRAPH_H

#include "vector.h"
#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>

template <typename VertexMark, typename EdgeMark>
class Graph
{
public:
    typedef Vector<Vector<EdgeMark>> MatrixType;
    typedef Vector<Vector<bool>> HasEdgeType;

    Graph() {}

    explicit Graph(size_t vertexCount) { resize(vertexCount); }

    Graph(size_t rows, size_t cols) : Graph(rows * cols) { buildGrid(rows, cols); }

    size_t vertexCount() const { return names_.size(); }

    void resize(size_t newCount)
    {
        size_t oldCount = names_.size();
        if (newCount < oldCount)
        {
            for (size_t u = 0; u < newCount; ++u)
            {
                Vector<EdgeMark> row = matrix_.get(u);
                row.resize(newCount);
                matrix_.set(u, row);

                Vector<bool> hRow = has_edge_.get(u);
                hRow.resize(newCount);
                has_edge_.set(u, hRow);
            }
        }
        names_.resize(newCount);
        vertex_marks_.resize(newCount);
        matrix_.resize(newCount);
        has_edge_.resize(newCount);
        for (size_t i = oldCount; i < newCount; ++i)
        {
            Vector<EdgeMark> row;
            row.resize(newCount);
            matrix_.set(i, row);

            Vector<bool> hRow;
            hRow.resize(newCount);
            has_edge_.set(i, hRow);
        }
    }

    size_t addVertex(const std::string &label = std::string())
    {
        size_t id = names_.size();
        names_.resize(id + 1);
        names_.set(id, label);
        vertex_marks_.resize(id + 1);

        size_t n = names_.size();
        matrix_.resize(n);
        has_edge_.resize(n);
        for (size_t i = 0; i < n; ++i)
        {
            Vector<EdgeMark> row = matrix_.get(i);
            row.resize(n);
            matrix_.set(i, row);

            Vector<bool> hRow = has_edge_.get(i);
            hRow.resize(n);
            has_edge_.set(i, hRow);
        }
        return id;
    }

    void removeVertex(size_t vertex)
    {
        checkVertex(vertex);
        size_t n = names_.size();

        for (size_t u = 0; u < n; ++u)
        {
            if (u == vertex) continue;
            Vector<bool> hRow = has_edge_.get(u);
            hRow.set(vertex, false);
            has_edge_.set(u, hRow);
        }

        shrinkMatrix(vertex, n - 1);

        Vector<std::string> newNames;
        Vector<VertexMark> newMarks;
        newNames.resize(n - 1);
        newMarks.resize(n - 1);

        size_t newIdx = 0;
        for (size_t i = 0; i < n; ++i)
        {
            if (i == vertex) continue;
            newNames.set(newIdx, names_.get(i));
            newMarks.set(newIdx, vertex_marks_.get(i));
            ++newIdx;
        }
        names_ = newNames;
        vertex_marks_ = newMarks;
    }

    void addEdge(size_t from, size_t to, const EdgeMark &mark = EdgeMark())
    {
        checkVertex(from);
        checkVertex(to);
        Vector<EdgeMark> row = matrix_.get(from);
        row.set(to, mark);
        matrix_.set(from, row);

        Vector<bool> hRow = has_edge_.get(from);
        hRow.set(to, true);
        has_edge_.set(from, hRow);
    }

    void removeEdge(size_t from, size_t to)
    {
        checkVertex(from);
        checkVertex(to);
        Vector<bool> hRow = has_edge_.get(from);
        hRow.set(to, false);
        has_edge_.set(from, hRow);
    }

    bool hasEdge(size_t from, size_t to) const
    {
        checkVertex(from);
        checkVertex(to);
        return has_edge_.get(from).get(to);
    }

    EdgeMark getEdgeMark(size_t from, size_t to) const
    {
        checkVertex(from);
        checkVertex(to);
        if (!has_edge_.get(from).get(to))
            throw std::runtime_error("Edge does not exist");
        return matrix_.get(from).get(to);
    }

    void setEdgeMark(size_t from, size_t to, const EdgeMark &mark)
    {
        checkVertex(from);
        checkVertex(to);
        if (!has_edge_.get(from).get(to))
            throw std::runtime_error("Edge does not exist");
        Vector<EdgeMark> row = matrix_.get(from);
        row.set(to, mark);
        matrix_.set(from, row);
    }

    void setVertexMark(size_t vertex, const VertexMark &label)
    {
        checkVertex(vertex);
        vertex_marks_.set(vertex, label);
    }

    VertexMark getVertexMark(size_t vertex) const
    {
        checkVertex(vertex);
        return vertex_marks_.get(vertex);
    }

    Vector<VertexMark> getVertexMarks() const { return vertex_marks_; }

    std::string getVertexName(size_t idx) const
    {
        checkVertex(idx);
        return names_.get(idx);
    }

    size_t findVertex(const std::string &name) const
    {
        for (size_t i = 0; i < names_.size(); ++i)
            if (names_.get(i) == name) return i;
        throw std::invalid_argument("Vertex not found: " + name);
    }

    class NeighborIterator
    {
    public:
        NeighborIterator(const Vector<bool>& row, size_t startIdx)
            : row_(row), currentIdx_(startIdx) { advance(); }

        size_t operator*() const { return currentIdx_; }

        NeighborIterator& operator++() { ++currentIdx_; advance(); return *this; }

        bool operator!=(const NeighborIterator& other) const { return currentIdx_ != other.currentIdx_; }

    private:
        void advance() {
            while (currentIdx_ < row_.size() && !row_.get(currentIdx_)) ++currentIdx_;
        }
        Vector<bool> row_;
        size_t currentIdx_;
    };

    NeighborIterator neighborsBegin(size_t vertex) const
    {
        checkVertex(vertex);
        return NeighborIterator(has_edge_.get(vertex), 0);
    }

    NeighborIterator neighborsEnd(size_t vertex) const
    {
        checkVertex(vertex);
        return NeighborIterator(has_edge_.get(vertex), has_edge_.get(vertex).size());
    }

    friend std::istream &operator>>(std::istream &is, Graph &g)
    {
        Graph temp;
        size_t vCount;
        if (!(is >> vCount)) return is;

        for (size_t i = 0; i < vCount; ++i)
        {
            std::string name;
            is >> name;
            temp.addVertex(name);
        }

        size_t eCount;
        if (!(is >> eCount)) return is;

        for (size_t i = 0; i < eCount; ++i)
        {
            std::string fromName, toName;
            EdgeMark mark;
            is >> fromName >> toName >> mark;
            size_t from = temp.findVertex(fromName);
            size_t to = temp.findVertex(toName);
            temp.addEdge(from, to, mark);
        }

        g = temp;
        return is;
    }

private:
    Vector<std::string> names_;
    Vector<VertexMark> vertex_marks_;
    MatrixType matrix_;
    HasEdgeType has_edge_;

    void checkVertex(size_t vertex) const
    {
        if (vertex >= names_.size())
            throw std::out_of_range("Vertex index out of range");
    }

    void shrinkMatrix(size_t removeIdx, size_t newSize)
    {
        MatrixType newMatrix;
        HasEdgeType newHasEdge;
        newMatrix.resize(newSize);
        newHasEdge.resize(newSize);

        size_t newI = 0;
        for (size_t i = 0; i < matrix_.size(); ++i)
        {
            if (i == removeIdx) continue;
            Vector<EdgeMark> newRow;
            Vector<bool> newHRow;
            newRow.resize(newSize);
            newHRow.resize(newSize);

            size_t newJ = 0;
            for (size_t j = 0; j < matrix_.get(i).size(); ++j)
            {
                if (j == removeIdx) continue;
                newRow.set(newJ, matrix_.get(i).get(j));
                newHRow.set(newJ, has_edge_.get(i).get(j));
                ++newJ;
            }
            newMatrix.set(newI, newRow);
            newHasEdge.set(newI, newHRow);
            ++newI;
        }
        matrix_ = newMatrix;
        has_edge_ = newHasEdge;
    }

    void buildGrid(size_t rows, size_t cols)
    {
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < cols; ++c)
            {
                size_t u = r * cols + c;
                if (c + 1 < cols) addEdge(u, u + 1, EdgeMark());
                if (r + 1 < rows) addEdge(u, u + cols, EdgeMark());
            }
    }
};

#endif