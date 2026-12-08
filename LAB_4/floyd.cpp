#include "graph.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

typedef Graph<std::string, int> NamedGraph;
typedef Vector<long long> DistanceRow;
typedef Vector<DistanceRow> DistanceMatrix;
typedef Vector<int> PathRow;
typedef Vector<PathRow> PathMatrix;
const long long INF = std::numeric_limits<long long>::max() / 4;

void floyd(const NamedGraph &graph, DistanceMatrix &distance, PathMatrix &next)
{
    size_t n = graph.size();
    distance.resize(n);
    next.resize(n);
    for (size_t i = 0; i < n; i++)
    {
        distance[i].resize(n);
        next[i].resize(n);
        for (size_t j = 0; j < n; j++)
        {
            distance[i][j] = i == j ? 0 : INF;
            next[i][j] = -1;
            if (graph.hasEdge(i, j) && graph.getEdgeLabel(i, j) < distance[i][j])
            {
                distance[i][j] = graph.getEdgeLabel(i, j);
                next[i][j] = static_cast<int>(j);
            }
        }
    }
    for (size_t k = 0; k < n; k++)
        for (size_t i = 0; i < n; i++)
            for (size_t j = 0; j < n; j++)
            {
                if (distance[i][k] == INF || distance[k][j] == INF) continue;
                long long candidate = distance[i][k] + distance[k][j];
                // Bound values during negative-cycle propagation to avoid overflow.
                if (candidate < -INF) candidate = -INF;
                if (candidate < distance[i][j])
                {
                    distance[i][j] = candidate;
                    next[i][j] = next[i][k];
                }
            }
}

void writePaths(std::ostream &output, const NamedGraph &graph,
                const DistanceMatrix &distance, const PathMatrix &next)
{
    for (size_t i = 0; i < graph.size(); i++)
        for (size_t j = 0; j < graph.size(); j++)
        {
            output << graph.getVertexLabel(i) << " -> " << graph.getVertexLabel(j) << ": ";
            bool negative = false;
            for (size_t k = 0; k < graph.size(); k++)
                if (distance[k][k] < 0 && distance[i][k] != INF && distance[k][j] != INF)
                    negative = true;
            if (negative) { output << "NEGATIVE CYCLE\n"; continue; }
            if (distance[i][j] == INF) { output << "NO PATH\n"; continue; }
            output << distance[i][j] << " | " << graph.getVertexLabel(i);
            size_t current = i;
            size_t steps = 0;
            while (current != j)
            {
                if (steps++ >= graph.size() || next[current][j] < 0)
                    throw std::runtime_error("Invalid path reconstruction");
                current = static_cast<size_t>(next[current][j]);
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
        DistanceMatrix distance;
        PathMatrix next;
        floyd(graph, distance, next);
        std::ofstream output(outputName);
        if (!output) throw std::runtime_error("Cannot open output file");
        writePaths(output, graph, distance, next);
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
