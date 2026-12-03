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
    graph.addEdge(0, 0, 1);
    graph.addEdge(0, 2, 2);
    graph.addEdge(0, 2, 3);
    graph.addEdge(4, 2, 5);
    if (graph.hasEdge(2, 0) || graph.edgeLabel(0, 2) != 3) return false;
    graph.setEdgeLabel(0, 2, 7);
    if (adjacent(graph, 0) != std::vector<std::size_t>{0, 2}) return false;
    auto copy = graph;
    graph.removeEdge(0, 0);
    graph.removeVertex(1);
    if (graph.size() != 4 || graph.edgeLabel(0, 1) != 7 || graph.edgeLabel(3, 1) != 5)
        return false;
    auto labels = graph.vertexLabels();
    if (labels.size() != 4 || labels[1] != "middle" || labels[3] != "last") return false;
    graph.removeVertex(1);
    if (!adjacent(graph, 0).empty() || !adjacent(graph, 2).empty()) return false;
    while (graph.size()) graph.removeVertex(0);
    return graph.addVertex("new") == 0 && copy.hasEdge(0, 0) && copy.vertexLabel(2) == "middle";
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
    try { graph.edgeLabel(0, 1); return false; } catch (const std::out_of_range &) {}
    try { graph.removeVertex(2); return false; } catch (const std::out_of_range &) {}
    return true;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    if (std::string(argv[1]) == "operations") return operations() ? 0 : 1;
    return streams() ? 0 : 1;
}
