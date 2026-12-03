#include "graph.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <vector>

struct Point
{
    int q;
    int r;
};

struct Field
{
    int radius = 0;
    int width = 1;
    int cheapest = std::numeric_limits<int>::max();
    Graph<int, int> graph;
    Point start{};
    Point goal{};

    bool contains(Point p) const
    {
        if (p.q < -radius || p.q > radius) return false;
        if (p.r < -radius || p.r > radius) return false;
        return std::abs(p.q + p.r) <= radius;
    }

    int vertex(Point p) const
    {
        int row = p.r + radius;
        int column = p.q + radius;
        return row * width + column;
    }

    Point coordinates(int vertexId) const
    {
        return {vertexId % width - radius, vertexId / width - radius};
    }
};

bool readField(std::istream &input, Field &field)
{
    int side;
    if (!(input >> side) || side < 1) return false;
    long long width = 2LL * side - 1;
    if (width > std::numeric_limits<int>::max() / width) return false;
    field.radius = side - 1;
    field.width = static_cast<int>(width);

    Vector<int> costs;
    for (int row = -field.radius; row <= field.radius; ++row)
    {
        for (int column = -field.radius; column <= field.radius; ++column)
        {
            if (!field.contains({column, row})) continue;
            int cost;
            if (!(input >> cost) || cost < 0) return false;
            costs.append(cost);
            field.cheapest = std::min(field.cheapest, cost);
        }
    }

    if (!(input >> field.start.q >> field.start.r >> field.goal.q >> field.goal.r)) return false;
    if (!field.contains(field.start) || !field.contains(field.goal)) return false;
    input >> std::ws;
    if (!input.eof()) return false;

    field.graph = Graph<int, int>(field.width, field.width);
    std::size_t nextCost = 0;
    for (int v = 0; v < field.width * field.width; ++v)
    {
        if (field.contains(field.coordinates(v)))
        {
            field.graph.setVertexLabel(v, costs[nextCost]);
            ++nextCost;
        }
    }
    return true;
}

void connectNeighbors(Field &field)
{
    const Point directions[] = {{1,0}, {0,1}, {-1,1}, {-1,0}, {0,-1}, {1,-1}};
    for (int v = 0; v < field.width * field.width; ++v)
    {
        Point current = field.coordinates(v);
        if (!field.contains(current)) continue;
        for (Point step : directions)
        {
            Point neighbor{current.q + step.q, current.r + step.r};
            if (!field.contains(neighbor)) continue;
            int next = field.vertex(neighbor);
            field.graph.addEdge(v, next, field.graph.vertexLabel(next));
        }
    }
}

long long remainingEstimate(const Field &field, Point current)
{
    int dq = current.q - field.goal.q;
    int dr = current.r - field.goal.r;
    int steps = std::max({std::abs(dq), std::abs(dr), std::abs(dq + dr)});
    return static_cast<long long>(steps) * field.cheapest;
}

struct Candidate
{
    int vertex;
    long long cost;
    long long estimatedTotal;

    bool operator<(const Candidate &other) const
    {
        if (estimatedTotal != other.estimatedTotal) return estimatedTotal > other.estimatedTotal;
        if (cost != other.cost) return cost > other.cost;
        return vertex > other.vertex;
    }
};

long long findPath(const Field &field, std::vector<int> &previous)
{
    int start = field.vertex(field.start);
    int goal = field.vertex(field.goal);
    std::vector<long long> best(field.graph.size(), std::numeric_limits<long long>::max());
    std::priority_queue<Candidate> pending;
    best[start] = 0;
    pending.push({start, 0, remainingEstimate(field, field.start)});
    while (!pending.empty())
    {
        Candidate current = pending.top();
        pending.pop();
        if (current.cost != best[current.vertex]) continue;
        if (current.vertex == goal) return current.cost;

        for (std::size_t neighbor : field.graph.neighbors(current.vertex))
        {
            int next = static_cast<int>(neighbor);
            long long cost = current.cost + field.graph.edgeLabel(current.vertex, next);
            if (cost >= best[next]) continue;
            best[next] = cost;
            previous[next] = current.vertex;
            long long estimate = remainingEstimate(field, field.coordinates(next));
            pending.push({next, cost, cost + estimate});
        }
    }
    return -1;
}

void printPath(const Field &field, const std::vector<int> &previous, long long cost)
{
    std::vector<int> path;
    int vertex = field.vertex(field.goal);
    while (vertex != -1)
    {
        path.push_back(vertex);
        vertex = previous[vertex];
    }
    std::reverse(path.begin(), path.end());
    std::cout << cost << '\n';
    for (int step : path)
    {
        Point cell = field.coordinates(step);
        std::cout << cell.q << ' ' << cell.r << '\n';
    }
}

int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    std::ifstream input(argv[1]);
    Field field;
    if (!readField(input, field)) return 1;
    connectNeighbors(field);
    std::vector<int> previous(field.graph.size(), -1);
    long long cost = findPath(field, previous);
    if (cost < 0) return 1;
    printPath(field, previous, cost);
    return 0;
}
