#include "graph.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

struct Path
{
    long long distance;
    size_t next;
};

std::istream &operator>>(std::istream &input, Path &path)
{
    int weight;
    if (input >> weight) path = Path{weight, 0};
    return input;
}

typedef Graph<std::string, Path> NamedGraph;

void floyd(NamedGraph &graph)
{
    const size_t n = graph.size();
    for (size_t i = 0; i < n; i++)
    {
        for (size_t j = 0; j < n; j++)
            if (graph.hasEdge(i, j))
                graph.setEdgeLabel(i, j, Path{graph.getEdgeLabel(i, j).distance, j});
        if (!graph.hasEdge(i, i) || graph.getEdgeLabel(i, i).distance > 0)
            graph.addEdge(i, i, Path{0, i});
    }
    for (size_t k = 0; k < n; k++)
        for (size_t i = 0; i < n; i++)
        {
            if (!graph.hasEdge(i, k)) continue;
            for (size_t j = 0; j < n; j++)
            {
                if (!graph.hasEdge(k, j)) continue;
                const Path &first = graph.getEdgeLabel(i, k);
                long long second = graph.getEdgeLabel(k, j).distance;
                const long long minimum = std::numeric_limits<long long>::min();
                long long candidate = second < 0 && first.distance < minimum - second
                                    ? minimum : first.distance + second;
                if (!graph.hasEdge(i, j) || candidate < graph.getEdgeLabel(i, j).distance)
                    graph.addEdge(i, j, Path{candidate, first.next});
            }
        }
}

void writePaths(std::ostream &output, const NamedGraph &graph)
{
    for (size_t i = 0; i < graph.size(); i++)
        for (size_t j = 0; j < graph.size(); j++)
        {
            output << graph.getVertexLabel(i) << " -> " << graph.getVertexLabel(j) << ": ";
            bool negative = false;
            for (size_t k = 0; k < graph.size(); k++)
                if (graph.getEdgeLabel(k, k).distance < 0 && graph.hasEdge(i, k) && graph.hasEdge(k, j))
                    negative = true;
            if (negative) { output << "NEGATIVE CYCLE\n"; continue; }
            if (!graph.hasEdge(i, j)) { output << "NO PATH\n"; continue; }
            output << graph.getEdgeLabel(i, j).distance << " | " << graph.getVertexLabel(i);
            size_t current = i;
            size_t steps = 0;
            while (current != j)
            {
                if (steps++ >= graph.size())
                    throw std::runtime_error("Invalid path reconstruction");
                current = graph.getEdgeLabel(current, j).next;
                output << ' ' << graph.getVertexLabel(current);
            }
            output << '\n';
        }
}

int main(int argc, char *argv[])
{
    try
    {
        const char *inputName = argc > 1 ? argv[1] : DEFAULT_INPUT_FILE;
        const char *outputName = argc > 2 ? argv[2] : "output.txt";
        if (argc > 3) throw std::runtime_error("Usage: Lab4Floyd [input] [output]");
        std::ifstream input(inputName);
        NamedGraph graph;
        graph.read(input);
        input >> std::ws;
        if (!input.eof()) throw std::runtime_error("Extra input data");
        if (graph.size() > static_cast<size_t>(std::numeric_limits<int>::max()))
            throw std::runtime_error("Too many vertices");
        floyd(graph);
        std::ofstream output(outputName);
        if (!output) throw std::runtime_error("Cannot open output file");
        writePaths(output, graph);
        output.close();
        if (!output) throw std::runtime_error("Cannot write output file");
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
