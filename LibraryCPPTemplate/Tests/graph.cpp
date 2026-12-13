#include "graph.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    Graph<int, std::string> graph(3);
    graph.set_vertex_label(0, "A");
    graph.set_vertex_label(1, "B");
    graph.set_vertex_label(2, "C");
    graph.add_edge(0, 2, 7);
    graph.add_edge(0, 1, 0);

    if (!graph.has_edge(0, 1) || graph.has_edge(1, 0) || graph.edge_label(0, 1) != 0)
    {
        std::cerr << "Directed or zero-weight edge is incorrect\n";
        return 1;
    }

    std::vector<std::size_t> neighbors;
    for (auto neighbor = graph.neighbors(0); neighbor.valid(); neighbor.advance())
    {
        neighbors.push_back(neighbor.vertex());
    }
    if (neighbors != std::vector<std::size_t>{1, 2})
    {
        std::cerr << "Neighbor iterator is incorrect\n";
        return 1;
    }

    const std::size_t added = graph.add_vertex("D");
    graph.add_edge(2, added, 8);
    graph.set_edge_label(0, 2, 5);
    graph.remove_vertex(1);
    const auto labels = graph.vertex_labels();
    if (added != 3 || labels.size() != 3 || labels.get(0) != "A" ||
        labels.get(1) != "C" || labels.get(2) != "D" ||
        graph.edge_label(0, 1) != 5 || graph.edge_label(1, 2) != 8)
    {
        std::cerr << "Vertex or edge data changed incorrectly on resize\n";
        return 1;
    }

    graph.remove_edge(0, 1);
    if (graph.has_edge(0, 1))
    {
        std::cerr << "Edge was not removed\n";
        return 1;
    }

    Graph<std::string, int> marked_graph;
    std::istringstream input("3 1 0 1 2 0 2 road");
    if (!marked_graph.read(input) || marked_graph.vertex_label(0) != 0 ||
        marked_graph.edge_label(0, 2) != "road" || marked_graph.has_edge(2, 0))
    {
        std::cerr << "Graph input is incorrect\n";
        return 1;
    }

    std::istringstream invalid("2 1 0 1 0 5 road");
    if (marked_graph.read(invalid) || marked_graph.size() != 3 ||
        marked_graph.edge_label(0, 2) != "road")
    {
        std::cerr << "Invalid graph input was not rejected\n";
        return 1;
    }
}
