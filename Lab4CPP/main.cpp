#include "graph.h"

#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using NamedGraph = Graph<int, std::string>;
using Distances = std::vector<std::vector<long long>>;
using NextVertices = std::vector<std::vector<std::size_t>>;

const long long INF = std::numeric_limits<long long>::max();

bool floyd(const NamedGraph &graph, Distances &distance, NextVertices &next)
{
    const std::size_t count = graph.size();
    for (std::size_t from = 0; from < count; ++from)
    {
        distance[from][from] = 0;
        for (auto neighbor = graph.neighbors(from); neighbor.valid(); neighbor.advance())
        {
            const std::size_t to = neighbor.vertex();
            const int weight = graph.edge_label(from, to);
            if (weight < distance[from][to])
            {
                distance[from][to] = weight;
                next[from][to] = to;
            }
        }
        if (distance[from][from] < 0)
        {
            return false;
        }
    }

    for (std::size_t via = 0; via < count; ++via)
    {
        for (std::size_t from = 0; from < count; ++from)
        {
            if (distance[from][via] == INF)
            {
                continue;
            }
            for (std::size_t to = 0; to < count; ++to)
            {
                if (distance[via][to] == INF)
                {
                    continue;
                }

                const long long through = distance[from][via] + distance[via][to];
                if (through < distance[from][to])
                {
                    distance[from][to] = through;
                    next[from][to] = next[from][via];
                    if (from == to && through < 0)
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

int print_longest_shortest_path(const NamedGraph &graph)
{
    const std::size_t count = graph.size();
    Distances distance(count, std::vector<long long>(count, INF));
    NextVertices next(count, std::vector<std::size_t>(count, count));
    if (!floyd(graph, distance, next))
    {
        std::cerr << "NEGATIVE CYCLE\n";
        return 1;
    }

    std::size_t start = count;
    std::size_t finish = count;
    for (std::size_t from = 0; from < count; ++from)
    {
        for (std::size_t to = 0; to < count; ++to)
        {
            if (from == to || distance[from][to] == INF)
            {
                continue;
            }
            if (start == count || distance[from][to] > distance[start][finish])
            {
                start = from;
                finish = to;
            }
        }
    }

    if (start == count)
    {
        std::cout << "NO PATH\n";
        return 0;
    }

    std::cout << distance[start][finish] << '\n';
    std::cout << graph.vertex_label(start);
    while (start != finish)
    {
        start = next[start][finish];
        std::cout << " -> " << graph.vertex_label(start);
    }
    std::cout << '\n';
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: Lab4CPP <input file>\n";
        return 1;
    }

    try
    {
        std::ifstream file(argv[1]);
        NamedGraph graph;
        if (!graph.read(file))
        {
            std::cerr << "Invalid graph input\n";
            return 1;
        }
        return print_longest_shortest_path(graph);
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
