#include "graph.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

void require(bool condition, const std::string &message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void test_constructors_and_resize()
{
    Graph<int, std::string> graph(3);
    require(graph.size() == 3, "Wrong vertex count");
    require(graph.has_vertex("0"), "Generated vertex 0 is missing");

    graph.add_vertex("custom", "custom mark");
    require(graph.size() == 4, "Vertex was not added");
    require(graph.get_vertex_mark("custom") == "custom mark", "Wrong vertex mark");

    graph.resize(2);
    require(graph.size() == 2, "Graph resize failed");

    Graph<int, std::string> grid(2, 3);
    require(grid.size() == 6, "Wrong grid size");
    require(grid.has_vertex("1_2"), "Grid vertex name is missing");

    grid.resize_grid(1, 2);
    require(grid.size() == 2 && grid.has_vertex("0_1"), "Grid resize failed");
}

void test_edges_and_marks()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A", "alpha");
    graph.add_vertex("B", "beta");
    graph.add_vertex("C", "gamma");

    graph.add_edge("A", "B", 10);
    require(graph.has_edge("A", "B"), "Added edge was not found");
    require(!graph.has_edge("B", "A"), "Graph is not directed");
    require(graph.get_edge_mark("A", "B") == 10, "Wrong edge mark");

    graph.set_edge_mark("A", "B", 15);
    require(graph.get_edge_mark("A", "B") == 15, "Edge mark update failed");

    graph.set_vertex_mark("B", "updated");
    require(graph.get_vertex_mark("B") == "updated", "Vertex mark update failed");

    Vector<std::string> marks = graph.get_vertex_marks();
    require(marks.size() == 3, "Wrong vertex marks vector size");
    require(marks.get(1) == "updated", "Wrong vertex marks vector value");

    graph.remove_edge("A", "B");
    require(!graph.has_edge("A", "B"), "Edge was not removed");
}

void test_neighbor_iterator()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A");
    graph.add_vertex("B");
    graph.add_vertex("C");
    graph.add_vertex("D");
    graph.add_edge("A", "B", 1);
    graph.add_edge("A", "D", 2);
    graph.add_edge("C", "A", 3);

    std::vector<std::string> neighbors;
    for (auto it = graph.begin_neighbors("A"); it != graph.end_neighbors("A"); ++it)
        neighbors.push_back(*it);

    require(neighbors.size() == 2, "Wrong number of neighbors");
    require(neighbors[0] == "B" && neighbors[1] == "D", "Wrong neighbor order");
}

void test_remove_vertex_and_copy()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A", "a");
    graph.add_vertex("B", "b");
    graph.add_vertex("C", "c");
    graph.add_edge("A", "B", 4);
    graph.add_edge("C", "B", 7);

    Graph<int, std::string> copy(graph);
    copy.set_edge_mark("A", "B", 9);
    require(graph.get_edge_mark("A", "B") == 4, "Graph copy is not independent");

    graph.remove_vertex("B");
    require(graph.size() == 2, "Vertex removal failed");
    require(!graph.has_vertex("B"), "Removed vertex still exists");
    require(!graph.has_edge("A", "C"), "Unexpected edge after vertex removal");
    require(copy.has_edge("A", "B"), "Original copy was changed");
}

void test_stream_read()
{
    std::istringstream input(
        "3 2\n"
        "s source\n"
        "a middle\n"
        "t sink\n"
        "s a 8\n"
        "a t 5\n"
    );

    Graph<int, std::string> graph;
    input >> graph;

    require(graph.size() == 3, "Wrong graph size after reading");
    require(graph.get_vertex_mark("s") == "source", "Wrong vertex mark after reading");
    require(graph.get_edge_mark("s", "a") == 8, "Wrong edge mark after reading");
}

void test_invalid_operations()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A");

    bool duplicate_thrown = false;
    try
    {
        graph.add_vertex("A");
    }
    catch (const std::invalid_argument &)
    {
        duplicate_thrown = true;
    }
    require(duplicate_thrown, "Duplicate vertex was accepted");

    bool missing_vertex_thrown = false;
    try
    {
        graph.get_vertex_mark("missing");
    }
    catch (const std::out_of_range &)
    {
        missing_vertex_thrown = true;
    }
    require(missing_vertex_thrown, "Missing vertex was accepted");

    bool missing_edge_thrown = false;
    try
    {
        graph.get_edge_mark("A", "A");
    }
    catch (const std::out_of_range &)
    {
        missing_edge_thrown = true;
    }
    require(missing_edge_thrown, "Missing edge mark was returned");
}

int main()
{
    try
    {
        test_constructors_and_resize();
        test_edges_and_marks();
        test_neighbor_iterator();
        test_remove_vertex_and_copy();
        test_stream_read();
        test_invalid_operations();
        std::cout << "All graph tests passed\n";
    }
    catch (const std::exception &error)
    {
        std::cerr << "Graph test failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
