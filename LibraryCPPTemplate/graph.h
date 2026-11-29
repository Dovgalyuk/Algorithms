#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include "vector.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <istream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>

using namespace std;

using GridVertex = pair<size_t, size_t>;  // cтрока столбец

template <typename EdgeLabel, typename VertexLabel>
class Graph
{
    struct Cell
    {
        optional<VertexLabel> label{in_place};
        array<optional<EdgeLabel>, 4> edgeLabels{};
    };

public:
    struct NeighborIterator
    {
        const Graph *graph;
        GridVertex from;
        size_t direction;

        GridVertex operator*() const
        {
            return *graph->neighborAt(from, direction);
        }

        NeighborIterator &operator++()
        {
            ++direction;
            skipMissing();
            return *this;
        }

        bool operator!=(const NeighborIterator &other) const
        {
            return direction != other.direction;
        }

        void skipMissing()
        {
            while (direction < 4 && !graph->cell(from).edgeLabels[direction])
                ++direction;
        }
    };

    struct NeighborRange
    {
        NeighborIterator first;
        NeighborIterator last;

        NeighborIterator begin() const { return first; }
        NeighborIterator end() const { return last; }
    };

    explicit Graph(size_t vertexCount = 0) : Graph(1, vertexCount)
    {
    }

    Graph(size_t rows, size_t columns) : rowCount(rows), columnCount(columns)
    {
        if (columns != 0 && rows > numeric_limits<size_t>::max() / columns)
            throw length_error("Grid is too large");

        cells.resize(rows * columns);
    }

    size_t rows() const { return rowCount; }
    size_t columns() const { return columnCount; }

    bool hasVertex(GridVertex vertex) const
    {
        return inside(vertex) && cell(vertex).label.has_value();
    }

    // изменение размера сетки 
    // новые вершины получают пометки по умолчанию
    void resize(size_t rows, size_t columns)
    {
        Graph replacement(rows, columns);
        const size_t keptRows = min(rows, rowCount);
        const size_t keptColumns = min(columns, columnCount);

        for (size_t row = 0; keptColumns != 0 && row < keptRows; ++row)
        {
            for (size_t column = 0; column < keptColumns; ++column)
            {
                const GridVertex vertex{row, column};
                auto &target = replacement.cell(vertex);
                target = cell(vertex);

                for (size_t direction = 0; direction < 4; ++direction)
                    if (!replacement.neighborAt(vertex, direction))
                        target.edgeLabels[direction].reset();
            }
        }

        *this = move(replacement);
    }

    // добавление вершины обратно в ранее удалённую клетку
    bool addVertex(GridVertex vertex, const VertexLabel &label = VertexLabel{})
    {
        if (!inside(vertex) || hasVertex(vertex))
            return false;

        cell(vertex).label.emplace(label);
        return true;
    }

    // удаление вершины и все её входящие и исходящие рёбра
    bool removeVertex(GridVertex vertex)
    {
        if (!hasVertex(vertex))
            return false;

        cell(vertex).label.reset();
        cell(vertex).edgeLabels = {};

        for (size_t direction = 0; direction < 4; ++direction)
        {
            const auto neighbor = neighborAt(vertex, direction);
            if (neighbor)
                cell(*neighbor).edgeLabels[(direction + 2) % 4].reset();
        }

        return true;
    }

    // добавление ориентированного ребра из from в to с заданной пометкой
    bool addEdge(GridVertex from, GridVertex to, const EdgeLabel &label = EdgeLabel{})
    {
        const auto direction = directionTo(from, to);
        if (!direction || cell(from).edgeLabels[*direction])
            return false;

        cell(from).edgeLabels[*direction].emplace(label);
        return true;
    }

    // удаление ребра из from в to, если оно существует
    bool removeEdge(GridVertex from, GridVertex to)
    {
        const auto direction = directionTo(from, to);
        if (!direction || !cell(from).edgeLabels[*direction])
            return false;

        cell(from).edgeLabels[*direction].reset();
        return true;
    }

    // проверка существует ли ребро из from в to
    bool hasEdge(GridVertex from, GridVertex to) const
    {
        const auto direction = directionTo(from, to);
        return direction && cell(from).edgeLabels[*direction].has_value();
    }

    // возврат пометки ребра из from в to
    const EdgeLabel &edgeLabel(GridVertex from, GridVertex to) const
    {
        const auto direction = requireEdge(from, to);
        return *cell(from).edgeLabels[direction];
    }

    // присвоение пометки существующего ребра из from в to
    void setEdgeLabel(GridVertex from, GridVertex to, const EdgeLabel &label)
    {
        const auto direction = requireEdge(from, to);
        *cell(from).edgeLabels[direction] = label;
    }

    // возврат пометки вершины
    const VertexLabel &vertexLabel(GridVertex vertex) const
    {
        requireVertex(vertex);
        return *cell(vertex).label;
    }

    // присвоение пометки существующей вершины
    void setVertexLabel(GridVertex vertex, const VertexLabel &label)
    {
        requireVertex(vertex);
        *cell(vertex).label = label;
    }

    // возврат вектора пометок всех существующих вершин в порядке строк
    Vector<VertexLabel> vertexLabels() const
    {
        Vector<VertexLabel> result;

        for (size_t i = 0; i < cells.size(); ++i)
        {
            if (cells[i].label)
            {
                const size_t index = result.size();
                result.resize(index + 1);
                result.set(index, *cells[i].label);
            }
        }

        return result;
    }

    // возврат диапазона для перебора исходящих соседей вершины
    NeighborRange neighbors(GridVertex vertex) const
    {
        requireVertex(vertex);
        NeighborIterator first{this, vertex, 0};
        first.skipMissing();
        return {first, {this, vertex, 4}};
    }

    // чтение графа из потока: размеры, пометки вершин по строкам, число рёбер и записи о рёбрах (строка_от столбец_от строка_до столбец_до пометка_ребра)
    friend istream &operator>>(istream &input, Graph &graph)
    {
        long long rows = 0;
        long long columns = 0;
        if (!(input >> rows >> columns))
            return input;

        if (rows < 0 || columns < 0 ||
            static_cast<uintmax_t>(rows) > numeric_limits<size_t>::max() ||
            static_cast<uintmax_t>(columns) > numeric_limits<size_t>::max())
        {
            input.setstate(ios::failbit);
            return input;
        }

        try
        {
            Graph parsed(static_cast<size_t>(rows), static_cast<size_t>(columns));

            for (size_t i = 0; i < parsed.cells.size(); ++i)
            {
                if (!(input >> *parsed.cells[i].label))
                    return input;
            }

            long long edgeCount = 0;
            if (!(input >> edgeCount))
                return input;

            if (edgeCount < 0)
            {
                input.setstate(ios::failbit);
                return input;
            }

            for (long long i = 0; i < edgeCount; ++i)
            {
                long long r1 = 0, c1 = 0, r2 = 0, c2 = 0;
                EdgeLabel label{};
                if (!(input >> r1 >> c1 >> r2 >> c2 >> label))
                    return input;

                if (r1 < 0 || r1 >= rows || c1 < 0 || c1 >= columns ||
                    r2 < 0 || r2 >= rows || c2 < 0 || c2 >= columns ||
                    !parsed.addEdge(
                        {static_cast<size_t>(r1), static_cast<size_t>(c1)},
                        {static_cast<size_t>(r2), static_cast<size_t>(c2)},
                        label))
                {
                    input.setstate(ios::failbit);
                    return input;
                }
            }

            graph = move(parsed);
        }
        catch (const length_error &)
        {
            input.setstate(ios::failbit);
        }

        return input;
    }

private:
    size_t rowCount;
    size_t columnCount;
    Vector<Cell> cells;

    bool inside(GridVertex vertex) const
    {
        return vertex.first < rowCount && vertex.second < columnCount;
    }

    size_t index(GridVertex vertex) const
    {
        return vertex.first * columnCount + vertex.second;
    }

    Cell &cell(GridVertex vertex) { return cells[index(vertex)]; }
    const Cell &cell(GridVertex vertex) const { return cells[index(vertex)]; }

    // направления идут по часовой стрелке: вверх, вправо, вниз, влево
    optional<GridVertex> neighborAt(GridVertex vertex, size_t direction) const
    {
        const auto [row, column] = vertex;

        if (direction == 0 && row > 0)
            return GridVertex{row - 1, column};
        if (direction == 1 && column + 1 < columnCount)
            return GridVertex{row, column + 1};
        if (direction == 2 && row + 1 < rowCount)
            return GridVertex{row + 1, column};
        if (direction == 3 && column > 0)
            return GridVertex{row, column - 1};

        return nullopt;
    }

    optional<size_t> directionTo(GridVertex from, GridVertex to) const
    {
        if (!hasVertex(from) || !hasVertex(to))
            return nullopt;

        for (size_t direction = 0; direction < 4; ++direction)
            if (neighborAt(from, direction) == to)
                return direction;

        return nullopt;
    }

    size_t requireEdge(GridVertex from, GridVertex to) const
    {
        const auto direction = directionTo(from, to);
        if (!direction || !cell(from).edgeLabels[*direction])
            throw out_of_range("Ребро не существует");

        return *direction;
    }

    void requireVertex(GridVertex vertex) const
    {
        if (!hasVertex(vertex))
            throw out_of_range("Vertex does not exist");
    }
};

#endif