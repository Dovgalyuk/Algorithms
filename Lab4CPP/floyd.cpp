#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include "graph.h"

using WeightedGraph = Graph<std::string, int>;
using Distances = Vector<Vector<long long>>;
using NextSteps = Vector<Vector<size_t>>;

const long long INF = std::numeric_limits<long long>::max();

bool floyd(const WeightedGraph &graph, Distances &distance, NextSteps &next)
{
    size_t n = graph.size();
    distance.resize(n);
    next.resize(n);

    for (size_t i = 0; i < n; ++i)
    {
        distance[i].resize(n);
        next[i].resize(n);
        for (size_t j = 0; j < n; ++j)
            distance[i][j] = INF;
        distance[i][i] = 0;

        for (const auto &edge : graph.neighbors(i))
        {
            if (edge.label < distance[i][edge.to])
            {
                distance[i][edge.to] = edge.label;
                next[i][edge.to] = edge.to;
            }
        }
        if (distance[i][i] < 0)
            return false;
    }

    for (size_t k = 0; k < n; ++k)
    {
        for (size_t i = 0; i < n; ++i)
        {
            if (distance[i][k] == INF)
                continue;

            for (size_t j = 0; j < n; ++j)
            {
                if (distance[k][j] == INF)
                    continue;

                long long candidate = distance[i][k] + distance[k][j];
                if (candidate < distance[i][j])
                {
                    if (i == j && candidate < 0)
                        return false;
                    distance[i][j] = candidate;
                    next[i][j] = next[i][k];
                }
            }
        }
    }
    return true;
}

void print_longest_path(const WeightedGraph &graph, const Distances &distance, const NextSteps &next)
{
    size_t n = graph.size();
    size_t from = n, to = n;
    for (size_t i = 0; i < n; ++i)
    {
        for (size_t j = 0; j < n; ++j)
        {
            if (i == j || distance[i][j] == INF)
                continue;

            if (from == n || distance[i][j] > distance[from][to])
            {
                from = i;
                to = j;
            }
        }
    }

    if (from == n)
    {
        std::cout << "No path\n";
        return;
    }

    std::cout << distance[from][to] << '\n';
    std::cout << graph.vertex_label(from);
    while (from != to)
    {
        from = next[from][to];
        std::cout << " -> " << graph.vertex_label(from);
    }
    std::cout << '\n';
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: Floyd <input_file>\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input)
    {
        std::cerr << "Cannot open file\n";
        return 1;
    }

    WeightedGraph graph;
    std::string extra;
    if (!graph.read(input) || (input >> extra))
    {
        std::cerr << "Invalid graph\n";
        return 1;
    }

    Distances distance;
    NextSteps next;
    if (floyd(graph, distance, next))
        print_longest_path(graph, distance, next);
    else
        std::cout << "Negative cycle\n";

    return 0;
}
