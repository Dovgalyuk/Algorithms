#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "graph.h"

void check(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void test_graph()
{
    Graph<std::string, int> graph(2);
    graph.set_vertex_label(0, "A");
    graph.set_vertex_label(1, "B");
    check(graph.add_edge(0, 1, 4), "Cannot add edge");
    check(!graph.has_edge(1, 0), "Reverse edge created");
    check(!graph.add_edge(0, 1, 8), "Duplicate edge accepted");
    check(graph.edge_label(0, 1) == 4, "Duplicate changed weight");

    size_t c = graph.add_vertex("C");
    check(c == 2 && graph.size() == 3, "Wrong vertex count");
    auto labels = graph.vertex_labels();
    check(labels.size() == 3 && labels[0] == "A" && labels[1] == "B" && labels[2] == "C",
          "Incorrect vertex labels");

    graph.set_edge_label(0, 1, 7);
    graph.add_edge(0, c, 5);
    graph.add_edge(c, 0, 3);

    int count = 0;
    for (const auto &edge : graph.neighbors(0))
    {
        check((edge.to == 1 && edge.label == 7) || (edge.to == c && edge.label == 5),
              "Invalid neighbor");
        ++count;
    }
    check(count == 2, "Wrong neighbor count");
    auto empty = graph.neighbors(1);
    check(empty.begin() == empty.end(), "Unexpected outgoing edge");

    auto copy = graph;
    check(copy.remove_edge(0, c) && !copy.has_edge(0, c), "Cannot remove last edge");
    check(!copy.remove_edge(0, c), "Removed missing edge");
    check(graph.has_edge(0, c), "Copy shares an adjacency list");

    graph.add_edge(1, c, 6);
    graph.add_edge(1, 1, 2);
    graph.remove_vertex(1);
    check(graph.size() == 2 && graph.vertex_label(1) == "C", "Wrong vertex after removal");
    check(graph.edge_label(0, 1) == 5 && graph.edge_label(1, 0) == 3,
          "Incorrect edge indices after removal");
    graph.remove_vertex(0);
    check(graph.size() == 1 && !graph.has_edge(0, 0), "Incoming edge not removed");
    graph.remove_vertex(0);
    check(graph.size() == 0, "Graph should be empty");
}

void test_input()
{
    Graph<std::string, int> graph;
    std::istringstream input("3 2 North South West North West 0 South North -2");
    check(graph.read(input), "Valid graph rejected");
    check(graph.vertex_label(2) == "West" && graph.edge_label(0, 2) == 0 &&
          graph.edge_label(1, 0) == -2, "Incorrect graph data");

    for (const char *text : {"2 1 A B A C 3", "2 0 A A", "2 1 A B A B", "2 2 A B A B 1 A B 2"})
    {
        std::istringstream invalid(text);
        check(!graph.read(invalid), "Invalid graph accepted");
        check(graph.size() == 3 && graph.edge_label(1, 0) == -2, "Failed read changed graph");
    }

    Graph<int, std::string> roads;
    std::istringstream other("2 1 11 22 22 11 bridge");
    check(roads.read(other) && roads.edge_label(1, 0) == "bridge", "Other label types failed");
}

int main()
{
    try
    {
        test_graph();
        test_input();
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
