#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include "vector.h"

#include <cstddef>
#include <ios>
#include <istream>
#include <limits>
#include <stdexcept>

template <typename EdgeLabel, typename VertexLabel>
class Graph
{
private:
    struct EdgeCell
    {
        bool exists = false;
        EdgeLabel label{};
    };

public:
    explicit Graph(size_t vertexCount)
    {
        vertexLabels_.resize(vertexCount);
        edgeCells_.resize(matrixSize(vertexCount));
    }

    size_t vertexCount() const
    {
        return vertexLabels_.size();
    }

    size_t addVertex(const VertexLabel &label)
    {
        const size_t oldCount = vertexCount();
        if(oldCount == std::numeric_limits<size_t>::max()){
            throw std::length_error("too many vertexs");
        }

        const size_t newCount = oldCount + 1;

        Vector<VertexLabel> newLabels = vertexLabels_;
        newLabels.resize(newCount);
        newLabels.set(oldCount, label);

        Vector<EdgeCell> newCells;
        newCells.resize(matrixSize(newCount));

        for(size_t from = 0; from < oldCount; from++)
        {
            for(size_t to = 0; to < oldCount; to++)
            {
                newCells.set(from * newCount + to, edgeCells_.get(from * oldCount + to));
            }
        }

        vertexLabels_.swap(newLabels);
        edgeCells_.swap(newCells);
        return oldCount;
    }

    void removeVertex(size_t vertex)
    {
        validateVertex(vertex);

        const size_t oldCount = vertexCount();
        const size_t newCount = oldCount - 1;

        Vector<VertexLabel> newLabels;
        newLabels.resize(newCount);

        for(size_t oldVertex = 0, newVertex = 0; oldVertex < oldCount; oldVertex++)
        {
            if(oldVertex == vertex){
                continue;
            }

            newLabels.set(newVertex, vertexLabels_.get(oldVertex));
            newVertex++;
        }

        Vector<EdgeCell> newCells;
        newCells.resize(matrixSize(newCount));

        for(size_t oldFrom = 0, newFrom = 0; oldFrom < oldCount; oldFrom++)
        {
            if(oldFrom == vertex){
                continue;
            }

            for(size_t oldTo = 0, newTo = 0; oldTo < oldCount; oldTo++)
            {
                if(oldTo == vertex){
                    continue;
                }

                newCells.set(newFrom * newCount + newTo, edgeCells_.get(oldFrom * oldCount + oldTo));
                newTo++;
            }
            newFrom++;
        }

        vertexLabels_.swap(newLabels);
        edgeCells_.swap(newCells);
    }

    void setVertexLabel(size_t vertex, const VertexLabel &label)
    {
        vertexLabels_.set(vertex, label);
    }

    VertexLabel getVertexLabel(size_t vertex) const
    {
        return vertexLabels_.get(vertex);
    }

    Vector<VertexLabel> getVertexLabels() const
    {
        return vertexLabels_;
    }

    bool findVertex(const VertexLabel &label, size_t &vertex) const
    {
        for(size_t i = 0; i < vertexCount(); ++i)
        {
            if(vertexLabels_.get(i) == label){
                vertex = i;
                return true;
            }
        }

        return false;
    }

    void addEdge(size_t from, size_t to, const EdgeLabel &label)
    {
        const size_t index = edgeIndex(from, to);

        EdgeCell cell;
        cell.exists = true;
        cell.label = label;
        edgeCells_.set(index, cell);
    }

    void removeEdge(size_t from, size_t to)
    {
        edgeCells_.set(edgeIndex(from, to), EdgeCell{});
    }

    bool hasEdge(size_t from, size_t to) const
    {
        return edgeCells_.get(edgeIndex(from, to)).exists;
    }

    void setEdgeLabel(size_t from, size_t to, const EdgeLabel &label)
    {
        const size_t index = edgeIndex(from, to);

        EdgeCell cell = edgeCells_.get(index);
        requireEdge(cell);
        cell.label = label;
        edgeCells_.set(index, cell);
    }

    EdgeLabel getEdgeLabel(size_t from, size_t to) const
    {
        const EdgeCell cell = edgeCells_.get(edgeIndex(from, to));
        requireEdge(cell);

        return cell.label;
    }

    class NeighborIterator
    {
    public:
        NeighborIterator(const Graph *graph, size_t source, size_t position)
            : graph_(graph), source_(source), position_(position)
        {
            skipMissingEdges();
        }

        size_t operator*() const
        {
            if(graph_ == nullptr || position_ >= graph_->vertexCount()){
                throw std::out_of_range("can't dereference end iterator");
            }

            return position_;
        }

        NeighborIterator &operator++()
        {
            if(graph_ == nullptr){
                throw std::logic_error("iterator is not attached to a graph");
            }

            if(position_ < graph_->vertexCount()){
                position_++;
            }

            skipMissingEdges();
            return *this;
        }

        NeighborIterator operator++(int)
        {
            NeighborIterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const NeighborIterator &other) const
        {
            return graph_ == other.graph_ &&
                    source_ == other.source_ &&
                    position_ == other.position_;
        }

        bool operator!=(const NeighborIterator &other) const
        {
            return !(*this == other);
        }

    private:
        const Graph *graph_;
        size_t source_;
        size_t position_;

        void skipMissingEdges()
        {
            if(graph_ == nullptr){
                return;
            }

            while (position_ < graph_->vertexCount() && !graph_->hasEdge(source_, position_))
            {
                position_++;
            }
        }
    };

    NeighborIterator neighborsBegin(size_t vertex) const
    {
        validateVertex(vertex);
        return NeighborIterator(this, vertex, 0);
    }

    NeighborIterator neighborsEnd(size_t vertex) const
    {
        validateVertex(vertex);
        return NeighborIterator(this, vertex, vertexCount());
    }

    std::istream &read(std::istream &input)
    {
        size_t count = 0;
        size_t edgeCount = 0;

        if(!(input >> count >> edgeCount)){
            return input;
        }

        Graph parsed(count);

        for(size_t i = 0; i < count; i++)
        {
            VertexLabel label{};
            if(!(input >> label)){
                return input;
            }

            for(size_t previous = 0; previous < i; previous++)
            {
                if(parsed.getVertexLabel(previous) == label){
                    input.setstate(std::ios::failbit);
                    return input;
                }
            }
            parsed.setVertexLabel(i, label);
        }

        for(size_t i = 0; i < edgeCount; i++)
        {
            VertexLabel fromLabel{};
            VertexLabel toLabel{};
            EdgeLabel edgeLabel{};

            if(!(input >> fromLabel >> toLabel >> edgeLabel)){
                return input;
            }

            size_t from = 0;
            size_t to = 0;

            if(!parsed.findVertex(fromLabel, from) || !parsed.findVertex(toLabel, to)){
                input.setstate(std::ios::failbit);
                return input;
            }

            parsed.addEdge(from, to, edgeLabel);
        }

        *this = parsed;
        return input;
    }

    friend std::istream &operator>>(std::istream &input, Graph &graph)
    {
        return graph.read(input);
    }

private:
    Vector<VertexLabel> vertexLabels_;
    Vector<EdgeCell> edgeCells_;

    static size_t matrixSize(size_t vertexCount)
    {
        if(vertexCount != 0 && vertexCount > std::numeric_limits<size_t>::max() / vertexCount){
            throw std::length_error("graph is too large");
        }

        return vertexCount * vertexCount;
    }

    void validateVertex(size_t vertex) const
    {
        if(vertex >= vertexCount()){
            throw std::out_of_range("vertex index is out of range");
        }
    }

    size_t edgeIndex(size_t from, size_t to) const
    {
        validateVertex(from);
        validateVertex(to);

        return from * vertexCount() + to;
    }

    static void requireEdge(const EdgeCell &cell)
    {
        if(!cell.exists){
            throw std::logic_error("edge doesn't exist");
        }
    }
};

#endif
