
#include <cstdlib>
#include <sstream>

#include "../graph.h"

void check(bool condition)
{
    if (!condition)
        std::abort();
}

int main()
{
    Graph<int, int> graph(4);

    graph.add_edge(0, 1, 10);
    graph.add_edge(0, 2, 20);
    graph.add_edge(1, 3, 30);

    check(graph.has_edge(0, 1));
    check(graph.has_edge(0, 2));
    check(!graph.has_edge(1, 0));

    check(graph.get_edge_mark(0, 1) == 10);

    graph.set_edge_mark(0, 1, 15);
    check(graph.get_edge_mark(0, 1) == 15);

    graph.set_vertex_mark(0, 100);
    graph.set_vertex_mark(1, 200);

    check(graph.get_vertex_mark(0) == 100);
    check(graph.get_vertex_mark(1) == 200);

    Vector<int> marks = graph.vertex_marks();

    check(marks.size() == 4);
    check(marks.get(0) == 100);
    check(marks.get(1) == 200);

    Graph<int, int>::NeighborIterator iterator =
        graph.neighbors(0);

    check(iterator.has_next());
    check(iterator.next() == 1);
    check(iterator.has_next());
    check(iterator.next() == 2);
    check(!iterator.has_next());

    graph.remove_edge(0, 1);
    check(!graph.has_edge(0, 1));

    size_t new_vertex = graph.add_vertex(400);

    check(new_vertex == 4);
    check(graph.get_vertex_mark(4) == 400);

    check(graph.get_vertex_mark(2) == 0);
    graph.remove_vertex(1);
    check(graph.get_vertex_mark(0) == 100);
    check(graph.get_vertex_mark(1) == 0);
    check(graph.get_vertex_mark(2) == 0);
    check(graph.get_vertex_mark(3) == 400);

    check(graph.has_edge(0, 1));

    std::istringstream input(
        "3\n"
        "0 1 10\n"
        "1 2 20\n");

    Graph<int, int> read_graph = Graph<int, int>::read(input);

    check(read_graph.has_edge(0, 1));
    check(read_graph.has_edge(1, 2));
    check(read_graph.get_edge_mark(0, 1) == 10);
    check(read_graph.get_edge_mark(1, 2) == 20);

    return 0;
}
