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
    require(graph.get_vertex_mark(graph.get_vertex_index("custom")) == "custom mark",
            "Wrong vertex mark");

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

    const size_t a = graph.get_vertex_index("A");
    const size_t b = graph.get_vertex_index("B");
    const size_t c = graph.get_vertex_index("C");

    graph.add_edge(a, b, 10);
    require(graph.has_edge(a, b), "Added edge was not found");
    require(!graph.has_edge(b, a), "Graph is not directed");
    require(graph.get_edge_mark(a, b) == 10, "Wrong edge mark");

    graph.set_edge_mark(a, b, 15);
    require(graph.get_edge_mark(a, b) == 15, "Edge mark update failed");

    graph.set_vertex_mark(b, "updated");
    require(graph.get_vertex_mark(b) == "updated", "Vertex mark update failed");

    Vector<std::string> marks = graph.get_vertex_marks();
    require(marks.size() == 3, "Wrong vertex marks vector size");
    require(marks.get(1) == "updated", "Wrong vertex marks vector value");

    graph.add_edge(c, a, 7);
    graph.remove_edge(a, b);
    require(!graph.has_edge(a, b), "Edge was not removed");
    require(graph.has_edge(c, a), "Removing an edge changed another edge");
}

void test_neighbor_iterator()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A");
    graph.add_vertex("B");
    graph.add_vertex("C");
    graph.add_vertex("D");

    const size_t a = graph.get_vertex_index("A");
    const size_t b = graph.get_vertex_index("B");
    const size_t d = graph.get_vertex_index("D");
    graph.add_edge(a, b, 1);
    graph.add_edge(a, d, 2);
    graph.add_edge(graph.get_vertex_index("C"), a, 3);

    std::vector<size_t> neighbors;
    for (auto it = graph.begin_neighbors(a); it != graph.end_neighbors(a); ++it)
        neighbors.push_back(*it);

    require(neighbors.size() == 2, "Wrong number of neighbors");
    require(neighbors[0] == b && neighbors[1] == d, "Wrong neighbor order");
}

void test_remove_vertex_and_copy()
{
    Graph<int, std::string> graph;
    graph.add_vertex("A", "a");
    graph.add_vertex("B", "b");
    graph.add_vertex("C", "c");

    const size_t a = graph.get_vertex_index("A");
    const size_t b = graph.get_vertex_index("B");
    const size_t c = graph.get_vertex_index("C");
    graph.add_edge(a, b, 4);
    graph.add_edge(c, b, 7);

    Graph<int, std::string> copy(graph);
    copy.set_edge_mark(a, b, 9);
    require(graph.get_edge_mark(a, b) == 4, "Graph copy is not independent");

    graph.remove_vertex(b);
    require(graph.size() == 2, "Vertex removal failed");
    require(!graph.has_vertex("B"), "Removed vertex still exists");
    require(!graph.has_edge(0, 1), "Unexpected edge after vertex removal");
    require(copy.has_edge(a, b), "Original copy was changed");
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

    const size_t s = graph.get_vertex_index("s");
    const size_t a = graph.get_vertex_index("a");
    require(graph.size() == 3, "Wrong graph size after reading");
    require(graph.get_vertex_mark(s) == "source", "Wrong vertex mark after reading");
    require(graph.get_edge_mark(s, a) == 8, "Wrong edge mark after reading");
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
        graph.get_vertex_index("missing");
    }
    catch (const std::out_of_range &)
    {
        missing_vertex_thrown = true;
    }
    require(missing_vertex_thrown, "Missing vertex was accepted");

    bool missing_edge_thrown = false;
    try
    {
        graph.get_edge_mark(0, 0);
    }
    catch (const std::out_of_range &)
    {
        missing_edge_thrown = true;
    }
    require(missing_edge_thrown, "Missing edge mark was returned");

    bool invalid_index_thrown = false;
    try
    {
        graph.set_vertex_mark(1, "invalid");
    }
    catch (const std::out_of_range &)
    {
        invalid_index_thrown = true;
    }
    require(invalid_index_thrown, "Invalid vertex index was accepted");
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
