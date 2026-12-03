#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "graph.h"

typedef Graph<std::string, int> TestGraph;

void check(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void test_vertices()
{
    bool thrown;
    TestGraph graph;
    check(graph.vertex_count() == 0, "Empty graph");

    check(graph.add_vertex("A", "first"), "Add vertex");
    check(graph.add_vertex("B"), "Add vertex with default label");
    check(!graph.add_vertex("A", "again"), "Reject duplicate vertex");
    check(graph.vertex_count() == 2, "Vertex count");

    check(graph.get_vertex_label("A") == "first", "Get vertex label");
    check(graph.get_vertex_label("B") == "", "Default vertex label");
    graph.set_vertex_label("B", "second");
    check(graph.get_vertex_label("B") == "second", "Set vertex label");

    Vector<std::string> labels = graph.vertex_labels();
    check(labels.size() == 2 && labels.get(0) == "first" && labels.get(1) == "second",
          "Vertex labels vector");
    labels.set(0, "changed");
    check(graph.get_vertex_label("A") == "first", "Labels vector is a copy");

    thrown = false;
    try { graph.get_vertex_label("X"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Get label of missing vertex");
    thrown = false;
    try { graph.set_vertex_label("X", "label"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Set label of missing vertex");
}

void test_edges()
{
    bool thrown;
    TestGraph graph;
    graph.add_vertex("A");
    graph.add_vertex("B");
    graph.add_vertex("C");

    check(graph.add_edge("A", "B", 5), "Add edge");
    check(!graph.add_edge("A", "B", 99), "Reject duplicate edge");
    check(graph.get_edge_label("A", "B") == 5, "Duplicate keeps old label");
    check(graph.has_edge("A", "B"), "Has edge");
    check(!graph.has_edge("B", "A"), "Edges are directed");
    check(!graph.has_edge("A", "C"), "No such edge");

    graph.set_edge_label("A", "B", 8);
    check(graph.get_edge_label("A", "B") == 8, "Set edge label");

    check(graph.add_edge("C", "C", 1), "Add loop");
    check(graph.has_edge("C", "C"), "Has loop");

    thrown = false;
    try { graph.add_edge("A", "X", 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Add edge to missing vertex");
    thrown = false;
    try { graph.add_edge("X", "A", 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Add edge from missing vertex");
    thrown = false;
    try { graph.has_edge("A", "X"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Has edge with missing vertex");
    thrown = false;
    try { graph.get_edge_label("B", "C"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Get label of missing edge");
    thrown = false;
    try { graph.set_edge_label("B", "C", 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Set label of missing edge");
}

void test_neighbors()
{
    bool thrown;
    TestGraph graph;
    graph.add_vertex("A");
    graph.add_vertex("B");
    graph.add_vertex("C");
    graph.add_edge("A", "B", 4);
    graph.add_edge("A", "C", 5);

    const TestGraph &view = graph;
    TestGraph::NeighborIterator it = view.neighbors("A");
    bool found_b = false, found_c = false;
    size_t count = 0;
    while (it.valid())
    {
        if (it.name() == "B" && it.label() == 4)
            found_b = true;
        if (it.name() == "C" && it.label() == 5)
            found_c = true;
        count++;
        it.next();
    }
    check(found_b && found_c && count == 2, "Iterate neighbors");

    it.next();
    check(!it.valid(), "Advance finished iterator");
    check(!view.neighbors("B").valid(), "Vertex without edges");
    thrown = false;
    try { view.neighbors("X"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Neighbors of missing vertex");
}

void test_remove_edge()
{
    bool thrown;
    TestGraph graph;
    graph.add_vertex("A");
    graph.add_vertex("B");
    graph.add_vertex("C");
    graph.add_vertex("D");
    graph.add_edge("A", "B", 1);
    graph.add_edge("A", "C", 2);
    graph.add_edge("A", "D", 3);

    check(graph.remove_edge("A", "C"), "Remove middle edge");
    check(!graph.has_edge("A", "C"), "Middle edge is gone");
    check(!graph.remove_edge("A", "C"), "Remove missing edge");
    check(graph.has_edge("A", "B") && graph.has_edge("A", "D"), "Other edges stay");

    check(graph.remove_edge("A", "B"), "Remove first edge");
    check(graph.remove_edge("A", "D"), "Remove last edge");
    check(!graph.neighbors("A").valid(), "No edges left");

    graph.add_edge("A", "B", 7);
    check(graph.get_edge_label("A", "B") == 7, "Add edge after removing all");
    thrown = false;
    try { graph.remove_edge("A", "X"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Remove edge to missing vertex");
}

void test_remove_vertex()
{
    bool thrown;
    TestGraph graph;
    graph.add_vertex("A", "a");
    graph.add_vertex("B", "b");
    graph.add_vertex("C", "c");
    graph.add_edge("A", "B", 1);
    graph.add_edge("B", "C", 2);
    graph.add_edge("C", "A", 3);
    graph.add_edge("B", "B", 4);

    graph.remove_vertex("B");
    check(graph.vertex_count() == 2, "Vertex count after remove");
    thrown = false;
    try { graph.get_vertex_label("B"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Removed vertex is gone");
    check(graph.has_edge("C", "A") && graph.get_edge_label("C", "A") == 3, "Other edges stay");
    check(!graph.has_edge("A", "C"), "No new edges appear");

    Vector<std::string> labels = graph.vertex_labels();
    check(labels.size() == 2 && labels.get(0) == "a" && labels.get(1) == "c", "Labels shift");

    check(graph.add_vertex("B"), "Add removed vertex again");
    check(!graph.has_edge("A", "B") && !graph.has_edge("B", "C"), "Old edges were removed");

    thrown = false;
    try { graph.remove_vertex("X"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Remove missing vertex");
    graph.remove_vertex("A");
    graph.remove_vertex("B");
    graph.remove_vertex("C");
    check(graph.vertex_count() == 0, "Remove all vertices");
}

void test_constructors()
{
    bool thrown;
    TestGraph sized(3);
    check(sized.vertex_count() == 3, "Graph with size");
    check(sized.get_vertex_label("0") == "" && sized.get_vertex_label("2") == "", "Default names");

    sized.resize(5);
    check(sized.vertex_count() == 5, "Resize up");
    sized.add_edge("0", "1", 1);
    sized.add_edge("0", "0", 2);
    sized.resize(1);
    check(sized.vertex_count() == 1, "Resize down");
    TestGraph::NeighborIterator it = sized.neighbors("0");
    check(it.valid() && it.name() == "0", "Loop stays after resize");
    it.next();
    check(!it.valid(), "Edge to removed vertex is gone");
    thrown = false;
    try { sized.get_vertex_label("1"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Resized vertex is gone");
    sized.resize(0);
    check(sized.vertex_count() == 0, "Resize to zero");

    TestGraph grid(2, 3);
    check(grid.vertex_count() == 6, "Grid size");
    check(grid.get_vertex_label("1_2") == "", "Grid names");
    thrown = false;
    try { grid.get_vertex_label("2_0"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Outside of grid");

    TestGraph original(2);
    original.add_edge("0", "1", 5);
    TestGraph copy(original);
    copy.add_edge("1", "0", 6);
    copy.set_edge_label("0", "1", 9);
    check(original.get_edge_label("0", "1") == 5 && !original.has_edge("1", "0"), "Copy is independent");

    copy = original;
    check(copy.get_edge_label("0", "1") == 5 && !copy.has_edge("1", "0"), "Assignment");
    copy = copy;
    check(copy.has_edge("0", "1"), "Self assignment");
}

void test_read()
{
    bool thrown;
    TestGraph graph;
    std::istringstream input("3 2\nA red\nB green\nC blue\nA B 5\nB C 7\n");
    graph.read(input);
    check(graph.vertex_count() == 3, "Read vertex count");
    check(graph.get_vertex_label("B") == "green", "Read vertex labels");
    check(graph.get_edge_label("A", "B") == 5 && graph.get_edge_label("B", "C") == 7, "Read edges");
    check(!graph.has_edge("B", "A"), "Read edges are directed");

    std::istringstream second("1 0\nX one\n");
    graph.read(second);
    check(graph.vertex_count() == 1 && graph.get_vertex_label("X") == "one", "Read replaces graph");
    thrown = false;
    try { graph.get_vertex_label("A"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Old vertices are gone");

    std::istringstream empty("0 0");
    graph.read(empty);
    check(graph.vertex_count() == 0, "Read empty graph");

    const char *invalid[] = {
        "-1 0",                // отрицательное число вершин
        "2 -1",                // отрицательное число рёбер
        "",                    // пустой ввод
        "2 0\nA x\n",          // вершин меньше, чем обещано
        "2 1\nA x\nB y\nA B",  // у ребра нет пометки
        "1 1\nA x\nA B 1\n"    // ребро в несуществующую вершину
    };
    for (const char *text : invalid)
    {
        TestGraph bad_graph;
        std::istringstream bad(text);
        bool rejected = false;
        try { bad_graph.read(bad); }
        catch (const std::exception &) { rejected = true; }
        check(rejected, "Invalid input rejected");
    }
}

int main()
{
    try
    {
        test_vertices();
        test_edges();
        test_neighbors();
        test_remove_edge();
        test_remove_vertex();
        test_constructors();
        test_read();
    }
    catch (const std::exception &error)
    {
        std::cerr << "Test failed: " << error.what() << '\n';
        return 1;
    }
    std::cout << "Graph tests passed\n";
    return 0;
}
