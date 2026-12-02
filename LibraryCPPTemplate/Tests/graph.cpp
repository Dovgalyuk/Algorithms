
#include <cassert>
#include <sstream>

#include "../graph.h"

int main()
{
    Graph<int, int> graph(4);

    graph.add_edge(0, 1, 10);
    graph.add_edge(0, 2, 20);
    graph.add_edge(1, 3, 30);

    assert(graph.has_edge(0, 1));
    assert(graph.has_edge(0, 2));
    assert(!graph.has_edge(1, 0));

    assert(graph.get_edge_mark(0, 1) == 10);

    graph.set_edge_mark(0, 1, 15);
    assert(graph.get_edge_mark(0, 1) == 15);

    graph.set_vertex_mark(0, 100);
    graph.set_vertex_mark(1, 200);

    assert(graph.get_vertex_mark(0) == 100);
    assert(graph.get_vertex_mark(1) == 200);

    Vector<int> marks = graph.vertex_marks();

    assert(marks.size() == 4);
    assert(marks.get(0) == 100);
    assert(marks.get(1) == 200);

    Graph<int, int>::NeighborIterator iterator =
        graph.neighbors(0);

    assert(iterator.has_next());
    assert(iterator.next() == 1);
    assert(iterator.has_next());
    assert(iterator.next() == 2);
    assert(!iterator.has_next());

    graph.remove_edge(0, 1);
    assert(!graph.has_edge(0, 1));

    size_t new_vertex = graph.add_vertex(400);

    assert(new_vertex == 4);
    assert(graph.get_vertex_mark(4) == 400);

    assert(graph.get_vertex_mark(2) == 0);
    assert(graph.get_vertex_mark(4) == 400);
    graph.remove_vertex(1);
    assert(graph.get_vertex_mark(0) == 100);
    assert(graph.get_vertex_mark(1) == 0);
    assert(graph.get_vertex_mark(2) == 0);
    assert(graph.get_vertex_mark(3) == 400);

    assert(graph.get_vertex_mark(0) == 100);
    assert(graph.get_vertex_mark(1) == 0);
    assert(graph.has_edge(0, 1));

    std::istringstream input(
        "3\n"
        "0 1 10\n"
        "1 2 20\n");

    Graph<int, int> read_graph = Graph<int, int>::read(input);

    assert(read_graph.has_edge(0, 1));
    assert(read_graph.has_edge(1, 2));
    assert(read_graph.get_edge_mark(0, 1) == 10);
    assert(read_graph.get_edge_mark(1, 2) == 20);

    return 0;
}
