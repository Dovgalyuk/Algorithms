#include <iostream>
#include <fstream>
#include <vector>
#include <limits>
#include <algorithm>
#include <cstdlib>
#include "graph.h"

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

    int rows, columns;
    input >> rows >> columns;

    if (!input || rows <= 0 || columns <= 0)
        return 1;

    int count = rows * columns * 2;

    Graph<int, int> graph(rows, columns);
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

    int startRow, startColumn, startTriangle;
    int endRow, endColumn, endTriangle;

    input >> startRow >> startColumn >> startTriangle;
    input >> endRow >> endColumn >> endTriangle;

    if (!input ||
        startRow < 0 || startRow >= rows ||
        startColumn < 0 || startColumn >= columns ||
        startTriangle < 0 || startTriangle > 1 ||
        endRow < 0 || endRow >= rows ||
        endColumn < 0 || endColumn >= columns ||
        endTriangle < 0 || endTriangle > 1)
        return 1;

    int start = (startRow * columns + startColumn) * 2 + startTriangle;
    int finish = (endRow * columns + endColumn) * 2 + endTriangle;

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
                    distance[i] + minCost *
                    (std::abs(i / 2 / columns - endRow) +
                        std::abs(i / 2 % columns - endColumn)) <
                    distance[current] + minCost *
                    (std::abs(current / 2 / columns - endRow) +
                        std::abs(current / 2 % columns - endColumn))))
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

    for (int v = finish; v != -1; v = parent[v])
        path.push_back(v);

    std::reverse(path.begin(), path.end());

    std::cout << "Minimum cost: " << distance[finish] << "\n";
    std::cout << "Path: ";

    for (int v : path)
        std::cout << v << " ";

    std::cout << "\n";

    return 0;
}
