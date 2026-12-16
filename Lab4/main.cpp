#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <algorithm>
#include <cmath>
#include "graph.h"

void triangle_center(int vertex, int side, double& x, double& y)
{
    int upCount = side * (side + 1) / 2;
    int row = 0;
    int column = 0;
    bool up = vertex < upCount;
    int index = up ? vertex : vertex - upCount;
    int rowLength = up ? side : side - 1;

    while (index >= rowLength - row)
    {
        index -= rowLength - row;
        ++row;
    }

    column = index;

    double x1, y1, x2, y2, x3, y3;

    if (up)
    {
        x1 = row + column * 0.5;
        y1 = column * 0.8660254037844386;
        x2 = row + 1 + column * 0.5;
        y2 = y1;
        x3 = row + (column + 1) * 0.5;
        y3 = (column + 1) * 0.8660254037844386;
    }
    else
    {
        x1 = row + 1 + column * 0.5;
        y1 = column * 0.8660254037844386;
        x2 = row + (column + 1) * 0.5;
        y2 = (column + 1) * 0.8660254037844386;
        x3 = row + 1 + (column + 1) * 0.5;
        y3 = (column + 1) * 0.8660254037844386;
    }

    x = (x1 + x2 + x3) / 3.0;
    y = (y1 + y2 + y3) / 3.0;
}

double heuristic(int first, int finish, int side, int minCost)
{
    double x1, y1, x2, y2;
    triangle_center(first, side, x1, y1);
    triangle_center(finish, side, x2, y2);

    double dx = x1 - x2;
    double dy = y1 - y2;
    return minCost * std::sqrt(dx * dx + dy * dy) * 1.1547005383792517;
}

int main(int argc, char* argv[])
{
    std::ifstream file;

    if (argc > 1)
    {
        file.open(argv[1]);

        if (!file)
            return 1;
    }

    std::istream& input = argc > 1 ? file : std::cin;

    int side;
    input >> side;

    if (!input || side <= 0)
        return 1;

    int count = side * side;
    Graph<int, int> graph(side);
    std::vector<int> costs(count);

    int minCost = std::numeric_limits<int>::max();

    for (int i = 0; i < count; ++i)
    {
        input >> costs[i];

        if (!input || costs[i] < 0)
            return 1;

        graph.set_vertex_data(i, costs[i]);
        minCost = std::min(minCost, costs[i]);
    }

    int start, finish;
    input >> start >> finish;

    if (!input || start < 0 || start >= count || finish < 0 || finish >= count)
        return 1;

    std::vector<long long> distance(count, std::numeric_limits<long long>::max());
    std::vector<int> parent(count, -1);
    std::vector<bool> used(count, false);
    std::vector<bool> open(count, false);

    distance[start] = costs[start];
    open[start] = true;

    while (true)
    {
        int current = -1;

        for (int i = 0; i < count; ++i)
        {
            if (open[i] &&
                (current == -1 ||
                    distance[i] + heuristic(i, finish, side, minCost) <
                    distance[current] + heuristic(current, finish, side, minCost)))
            {
                current = i;
            }
        }

        if (current == -1 || current == finish)
            break;

        open[current] = false;
        used[current] = true;

        auto it = graph.neighbors(current);

        while (it.has_next())
        {
            int next = static_cast<int>(it.next());

            if (used[next])
                continue;

            long long newDistance =
                distance[current] + graph.get_vertex_data(next);

            if (newDistance < distance[next])
            {
                distance[next] = newDistance;
                parent[next] = current;
                open[next] = true;
            }
        }
    }

    if (distance[finish] == std::numeric_limits<long long>::max())
    {
        std::cout << "Path not found\n";
        return 0;
    }

    std::vector<int> path;

    for (int vertex = finish; vertex != -1; vertex = parent[vertex])
        path.push_back(vertex);

    std::reverse(path.begin(), path.end());

    std::cout << "Minimum cost: " << distance[finish] << "\n";
    std::cout << "Path: ";

    for (int vertex : path)
        std::cout << vertex << " ";

    std::cout << "\n";
    return 0;
}
