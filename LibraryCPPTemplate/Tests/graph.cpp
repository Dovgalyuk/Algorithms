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

    check(graph.add_vertex(0, "first"), "Add vertex");
    check(graph.add_vertex(1), "Add vertex with default label");
    check(!graph.add_vertex(0, "again"), "Reject duplicate vertex");
    check(graph.vertex_count() == 2, "Vertex count");

    check(graph.get_vertex_label(0) == "first", "Get vertex label");
    check(graph.get_vertex_label(1) == "", "Default vertex label");
    graph.set_vertex_label(1, "second");
    check(graph.get_vertex_label(1) == "second", "Set vertex label");

    Vector<std::string> labels = graph.vertex_labels();
    check(labels.size() == 2 && labels.get(0) == "first" && labels.get(1) == "second",
          "Vertex labels vector");
    labels.set(0, "changed");
    check(graph.get_vertex_label(0) == "first", "Labels vector is a copy");

    // Номера вершин не обязаны идти подряд
    check(graph.add_vertex(100, "far"), "Add vertex with big id");
    check(graph.get_vertex_label(100) == "far", "Get label by big id");

    thrown = false;
    try { graph.get_vertex_label(9); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Get label of missing vertex");

    thrown = false;
    try { graph.set_vertex_label(9, "label"); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Set label of missing vertex");
}

void test_edges()
{
    bool thrown;

    TestGraph graph;
    graph.add_vertex(0);
    graph.add_vertex(1);
    graph.add_vertex(2);

    check(graph.add_edge(0, 1, 5), "Add edge");
    check(!graph.add_edge(0, 1, 99), "Reject duplicate edge");
    check(graph.get_edge_label(0, 1) == 5, "Duplicate keeps old label");
    check(graph.has_edge(0, 1), "Has edge");
    check(!graph.has_edge(1, 0), "Edges are directed");
    check(!graph.has_edge(0, 2), "No such edge");

    graph.set_edge_label(0, 1, 8);
    check(graph.get_edge_label(0, 1) == 8, "Set edge label");

    check(graph.add_edge(2, 2, 1), "Add loop");
    check(graph.has_edge(2, 2), "Has loop");

    thrown = false;
    try { graph.add_edge(0, 9, 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Add edge to missing vertex");

    thrown = false;
    try { graph.add_edge(9, 0, 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Add edge from missing vertex");

    thrown = false;
    try { graph.has_edge(0, 9); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Has edge with missing vertex");

    thrown = false;
    try { graph.get_edge_label(1, 2); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Get label of missing edge");

    thrown = false;
    try { graph.set_edge_label(1, 2, 1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Set label of missing edge");
}

void test_neighbors()
{
    bool thrown;

    TestGraph graph;
    graph.add_vertex(0);
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_edge(0, 1, 4);
    graph.add_edge(0, 2, 5);

    const TestGraph &view = graph;
    TestGraph::NeighborIterator it = view.neighbors(0);
    bool found_1 = false, found_2 = false;
    size_t count = 0;
    while (it.valid())
    {
        if (it.vertex() == 1 && it.label() == 4)
            found_1 = true;
        if (it.vertex() == 2 && it.label() == 5)
            found_2 = true;
        count++;
        it.next();
    }
    check(found_1 && found_2 && count == 2, "Iterate neighbors");

    it.next();
    check(!it.valid(), "Advance finished iterator");
    check(!view.neighbors(1).valid(), "Vertex without edges");

    thrown = false;
    try { view.neighbors(9); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Neighbors of missing vertex");
}

void test_remove_edge()
{
    bool thrown;

    TestGraph graph;
    graph.add_vertex(0);
    graph.add_vertex(1);
    graph.add_vertex(2);
    graph.add_vertex(3);
    graph.add_edge(0, 1, 1);
    graph.add_edge(0, 2, 2);
    graph.add_edge(0, 3, 3);

    check(graph.remove_edge(0, 2), "Remove middle edge");
    check(!graph.has_edge(0, 2), "Middle edge is gone");
    check(!graph.remove_edge(0, 2), "Remove missing edge");
    check(graph.has_edge(0, 1) && graph.has_edge(0, 3), "Other edges stay");

    check(graph.remove_edge(0, 1), "Remove first edge");
    check(graph.remove_edge(0, 3), "Remove last edge");
    check(!graph.neighbors(0).valid(), "No edges left");

    graph.add_edge(0, 1, 7);
    check(graph.get_edge_label(0, 1) == 7, "Add edge after removing all");

    thrown = false;
    try { graph.remove_edge(0, 9); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Remove edge to missing vertex");
}

void test_remove_vertex()
{
    bool thrown;

    TestGraph graph;
    graph.add_vertex(0, "a");
    graph.add_vertex(1, "b");
    graph.add_vertex(2, "c");
    graph.add_edge(0, 1, 1);
    graph.add_edge(1, 2, 2);
    graph.add_edge(2, 0, 3);
    graph.add_edge(1, 1, 4);

    graph.remove_vertex(1);
    check(graph.vertex_count() == 2, "Vertex count after remove");

    thrown = false;
    try { graph.get_vertex_label(1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Removed vertex is gone");

    check(graph.has_edge(2, 0) && graph.get_edge_label(2, 0) == 3, "Other edges stay");
    check(!graph.has_edge(0, 2), "No new edges appear");
    check(graph.get_vertex_label(2) == "c", "Ids of other vertices do not change");

    Vector<std::string> labels = graph.vertex_labels();
    check(labels.size() == 2 && labels.get(0) == "a" && labels.get(1) == "c", "Labels after remove");

    check(graph.add_vertex(1), "Add removed vertex again");
    check(!graph.has_edge(0, 1) && !graph.has_edge(1, 2), "Old edges were removed");

    thrown = false;
    try { graph.remove_vertex(9); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Remove missing vertex");

    graph.remove_vertex(0);
    graph.remove_vertex(1);
    graph.remove_vertex(2);
    check(graph.vertex_count() == 0, "Remove all vertices");
}

void test_constructors()
{
    bool thrown;

    TestGraph sized(3);
    check(sized.vertex_count() == 3, "Graph with size");
    check(sized.get_vertex_label(0) == "" && sized.get_vertex_label(2) == "", "Vertices 0..2 exist");

    sized.resize(5);
    check(sized.vertex_count() == 5, "Resize up");
    check(sized.get_vertex_label(4) == "", "New vertices are numbered");
    sized.add_edge(0, 1, 1);
    sized.add_edge(0, 0, 2);
    sized.resize(1);
    check(sized.vertex_count() == 1, "Resize down");

    TestGraph::NeighborIterator it = sized.neighbors(0);
    check(it.valid() && it.vertex() == 0, "Loop stays after resize");
    it.next();
    check(!it.valid(), "Edge to removed vertex is gone");

    thrown = false;
    try { sized.get_vertex_label(1); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Resized vertex is gone");

    sized.resize(0);
    check(sized.vertex_count() == 0, "Resize to zero");

    TestGraph grid(2, 3);
    check(grid.vertex_count() == 6, "Grid size");
    check(grid.get_vertex_label(5) == "", "Last grid vertex");

    thrown = false;
    try { grid.get_vertex_label(6); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Outside of grid");

    TestGraph original(2);
    original.add_edge(0, 1, 5);
    TestGraph copy(original);
    copy.add_edge(1, 0, 6);
    copy.set_edge_label(0, 1, 9);
    check(original.get_edge_label(0, 1) == 5 && !original.has_edge(1, 0), "Copy is independent");

    copy = original;
    check(copy.get_edge_label(0, 1) == 5 && !copy.has_edge(1, 0), "Assignment");
    copy = copy;
    check(copy.has_edge(0, 1), "Self assignment");
}

void test_read()
{
    bool thrown;

    TestGraph graph;
    std::istringstream input("3 2\n0 red\n1 green\n2 blue\n0 1 5\n1 2 7\n");
    graph.read(input);
    check(graph.vertex_count() == 3, "Read vertex count");
    check(graph.get_vertex_label(1) == "green", "Read vertex labels");
    check(graph.get_edge_label(0, 1) == 5 && graph.get_edge_label(1, 2) == 7, "Read edges");
    check(!graph.has_edge(1, 0), "Read edges are directed");

    std::istringstream second("1 0\n7 one\n");
    graph.read(second);
    check(graph.vertex_count() == 1 && graph.get_vertex_label(7) == "one", "Read replaces graph");

    thrown = false;
    try { graph.get_vertex_label(0); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Old vertices are gone");

    std::istringstream empty("0 0");
    graph.read(empty);
    check(graph.vertex_count() == 0, "Read empty graph");

    const char *invalid[] = {
        "-1 0",                    // отрицательное число вершин
        "2 -1",                    // отрицательное число рёбер
        "",                        // пустой ввод
        "2 0\n0 x\n",              // вершин меньше, чем обещано
        "2 1\n0 a\n1 b\n0 1",      // у ребра нет пометки
        "1 1\n0 x\n0 5 1\n"        // ребро в несуществующую вершину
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