#include "graph.h"

#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <string>

struct Path
{
    long long distance;
    std::size_t next;
};

using NamedGraph = Graph<int, std::string>;
using PathGraph = Graph<Path, std::string>;

bool floyd(const NamedGraph &graph, PathGraph &paths)
{
    const std::size_t count = graph.size();
    for (std::size_t from = 0; from < count; ++from)
    {
        for (auto neighbor = graph.neighbors(from); neighbor.valid(); neighbor.advance())
        {
            const std::size_t to = neighbor.vertex();
            const int weight = graph.edge_label(from, to);
            if (from == to && weight < 0)
            {
                return false;
            }
            paths.add_edge(from, to, {weight, to});
        }
        paths.add_edge(from, from, {0, from});
    }

    for (std::size_t via = 0; via < count; ++via)
    {
        for (std::size_t from = 0; from < count; ++from)
        {
            if (!paths.has_edge(from, via))
            {
                continue;
            }
            const Path first = paths.edge_label(from, via);
            for (std::size_t to = 0; to < count; ++to)
            {
                if (!paths.has_edge(via, to))
                {
                    continue;
                }

                const long long through = first.distance + paths.edge_label(via, to).distance;
                if (!paths.has_edge(from, to) || through < paths.edge_label(from, to).distance)
                {
                    if (from == to && through < 0)
                    {
                        return false;
                    }
                    paths.add_edge(from, to, {through, first.next});
                }
            }
        }
    }
    return true;
}

int print_longest_shortest_path(const NamedGraph &graph)
{
    const std::size_t count = graph.size();
    PathGraph paths(count);
    if (!floyd(graph, paths))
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
            if (from == to || !paths.has_edge(from, to))
            {
                continue;
            }
            if (start == count ||
                paths.edge_label(from, to).distance > paths.edge_label(start, finish).distance)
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

    std::cout << paths.edge_label(start, finish).distance << '\n';
    std::cout << graph.vertex_label(start);
    while (start != finish)
    {
        start = paths.edge_label(start, finish).next;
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
