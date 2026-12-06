#include "graph.h"
#include <sstream>
#include <string>
#include <vector>

using TestGraph = Graph<int, std::string>;

std::vector<std::size_t> adjacent(const TestGraph &graph, std::size_t v)
{
    std::vector<std::size_t> result;
    for (auto neighbor : graph.neighbors(v)) result.push_back(neighbor);
    return result;
}

bool operations()
{
    TestGraph graph(2, 2);
    if (graph.size() != 4 || graph.addVertex("last") != 4) return false;
    graph.setVertexLabel(2, "middle");
    if (!graph.hasEdge(0, 1) || graph.hasEdge(0, 3) || graph.hasEdge(0, 0)) return false;
    graph.setEdgeLabel(0, 1, 7);
    graph.setEdgeLabel(1, 0, 5);
    if (graph.edgeLabel(0, 1) != 7 || graph.edgeLabel(1, 0) != 5) return false;

    auto copy = graph;
    graph.removeVertex(1);
    auto labels = graph.vertexLabels();
    if (labels.size() != 4 || labels[1] != "middle" || labels[3] != "last") return false;
    if (adjacent(graph, 0) != std::vector<std::size_t>{2}) return false;
    if (adjacent(graph, 2) != std::vector<std::size_t>{3, 4, 0}) return false;
    if (graph.addVertex("new") != 1 || graph.edgeLabel(0, 1) != 0) return false;
    if (graph.edgeLabel(1, 0) != 0 || copy.edgeLabel(1, 0) != 5) return false;
    return adjacent(graph, 2) == std::vector<std::size_t>{3, 4, 0, 1};
}

bool iteratorValues()
{
    TestGraph graph(3, 3);
    if (adjacent(graph, 4) != std::vector<std::size_t>{5, 7, 6, 3, 1, 2}) return false;
    if (adjacent(graph, 0) != std::vector<std::size_t>{1, 3}) return false;
    if (adjacent(graph, 2) != std::vector<std::size_t>{5, 4, 1}) return false;
    if (adjacent(graph, 5) != std::vector<std::size_t>{8, 7, 4, 2}) return false;
    graph.removeVertex(5);
    graph.removeVertex(1);
    if (adjacent(graph, 4) != std::vector<std::size_t>{7, 6, 3, 2}) return false;
    TestGraph single(1);
    return adjacent(single, 0).empty();
}

bool streams()
{
    TestGraph graph(3);
    std::istringstream input("2 1 left right 1 0 42");
    if (!(input >> graph) || graph.size() != 2 || graph.edgeLabel(1, 0) != 42) return false;
    for (const char *bad : {"-1 0", "1 -1", "2 0 one", "1 1 v 0 2 7", "1 1 v 0 0"})
    {
        std::istringstream broken(bad);
        if ((broken >> graph) || graph.vertexLabel(1) != "right") return false;
    }
    try { graph.edgeLabel(0, 0); return false; } catch (const std::out_of_range &) {}
    try { graph.removeVertex(2); return false; } catch (const std::out_of_range &) {}
    return true;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    if (std::string(argv[1]) == "operations") return operations() ? 0 : 1;
    if (std::string(argv[1]) == "iterator") return iteratorValues() ? 0 : 1;
    if (std::string(argv[1]) == "streams") return streams() ? 0 : 1;
    return 1;
}
