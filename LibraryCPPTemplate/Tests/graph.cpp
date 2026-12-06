#include <iostream>
#include <sstream>
#include "graph.h"

int main()
{
    Graph<int, int> graph(4);

    graph.set_vertex_data(0, 10);
    graph.set_vertex_data(1, 20);

    graph.add_edge(0, 1, 5);
    graph.add_edge(0, 2, 7);
    graph.add_edge(1, 3, 3);

    if (graph.get_vertex_data(0) != 10 ||
        graph.get_vertex_data(1) != 20)
        return 1;

    if (!graph.has_edge(0, 1))
        return 1;

    if (graph.get_edge_data(0, 1) != 5)
        return 1;

    auto it = graph.neighbors(0);

    if (it.next() != 1 || it.next() != 2 || it.has_next())
        return 1;

    graph.remove_edge(0, 1);

    if (graph.has_edge(0, 1))
        return 1;

    graph.add_edge(0, 0, 15);

    if (!graph.has_edge(0, 0) ||
        graph.get_vertex_data(0) != 10 ||
        graph.get_edge_data(0, 0) != 15)
        return 1;

    graph.remove_edge(0, 0);

    if (graph.has_edge(0, 0) ||
        graph.get_vertex_data(0) != 10)
        return 1;

    graph.remove_vertex(2);

    if (graph.size() != 3 || !graph.has_edge(1, 2))
        return 1;

    graph.add_vertex(30);

    if (graph.size() != 4 ||
        graph.get_vertex_data(3) != 30)
        return 1;

    graph.resize(5);

    if (graph.size() != 5 ||
        !graph.has_edge(1, 2) ||
        graph.get_vertex_data(0) != 10)
        return 1;

    graph.resize(3);

    if (graph.size() != 3 ||
        !graph.has_edge(1, 2))
        return 1;

    std::istringstream input("2 10 20 0 5 0 0");

    graph.read(input);

    if (graph.size() != 2 ||
        !graph.has_edge(0, 1) ||
        graph.get_edge_data(0, 1) != 5 ||
        graph.get_vertex_data(0) != 10 ||
        graph.get_vertex_data(1) != 20)
        return 1;

    Vector<int> vertexData = graph.get_vertex_data();

    if (vertexData.size() != 2 ||
        vertexData.get(0) != 10 ||
        vertexData.get(1) != 20)
        return 1;

    std::cout << "Graph test passed\n";
}
