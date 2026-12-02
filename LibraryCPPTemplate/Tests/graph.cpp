#include <iostream>
#include <sstream>
#include "graph.h"

using namespace std;

#define CHECK(cond)                                                               \
    do                                                                            \
    {                                                                             \
        if (!(cond))                                                              \
        {                                                                         \
            cerr << "Check failed: " << #cond << " at line " << __LINE__ << "\n"; \
            return 1;                                                             \
        }                                                                         \
    } while (0)

int main()
{
    Graph<string, int> graph;

    size_t a = graph.add_vertex("DataA");
    size_t b = graph.add_vertex("DataB");
    size_t c = graph.add_vertex("DataC");
    CHECK(a == 0 && b == 1 && c == 2);
    CHECK(graph.vertex_count() == 3);

    CHECK(graph.get_vertex_data(a) == "DataA");
    graph.set_vertex_data(a, "UpdatedA");
    CHECK(graph.get_vertex_data(a) == "UpdatedA");

    CHECK(graph.add_edge(a, b, 10));
    CHECK(graph.add_edge(a, c, 20));
    CHECK(graph.add_edge(b, c, 30));
    CHECK(graph.has_edge(a, b));
    CHECK(graph.has_edge(a, c));
    CHECK(graph.has_edge(b, c));
    CHECK(!graph.has_edge(c, a));

    CHECK(graph.get_edge_data(a, b) == 10);
    graph.set_edge_data(a, b, 15);
    CHECK(graph.get_edge_data(a, b) == 15);

    {
        int neighbor_count = 0;
        int sum_weights = 0;
        for (auto it = graph.get_neighbors(a); it.has_next(); ++it)
        {
            neighbor_count++;
            sum_weights += it.data();
            CHECK(it.to() == b || it.to() == c);
        }
        CHECK(neighbor_count == 2);
        CHECK(sum_weights == 15 + 20);
    }

    {
        auto all_data = graph.get_all_vertex_data();
        CHECK(all_data.size() == 3);
    }

    CHECK(graph.remove_edge(a, b));
    CHECK(!graph.has_edge(a, b));
    CHECK(!graph.remove_edge(a, b));

    CHECK(graph.add_edge(c, b, 40));
    CHECK(graph.has_edge(c, b));
    CHECK(graph.remove_vertex(b));
    CHECK(graph.vertex_count() == 2);
    CHECK(graph.has_edge(0, 1));
    CHECK(graph.get_edge_data(0, 1) == 20);
    CHECK(graph.get_vertex_data(1) == "DataC");

    {
        Graph<int, int> count_graph(4);
        CHECK(count_graph.vertex_count() == 4);
        CHECK(count_graph.has_vertex(0));
        CHECK(count_graph.has_vertex(3));
        CHECK(!count_graph.has_vertex(4));
    }

    {
        Graph<int, int> grid_graph(2, 3, true, 1);
        CHECK(grid_graph.vertex_count() == 6);
        CHECK(grid_graph.has_vertex(0));
        CHECK(grid_graph.has_vertex(5));
        CHECK(grid_graph.has_edge(0, 1));
        CHECK(grid_graph.has_edge(0, 3));
        CHECK(!grid_graph.has_edge(0, 5));
    }

    {
        string input =
            "3\n"
            "2\n"
            "0 1 50\n"
            "1 2 100\n";
        stringstream ss(input);
        Graph<int, int> stream_graph;
        stream_graph.read(ss);

        CHECK(stream_graph.vertex_count() == 3);
        CHECK(stream_graph.has_vertex(0));
        CHECK(stream_graph.has_vertex(1));
        CHECK(stream_graph.has_vertex(2));
        CHECK(stream_graph.has_edge(0, 1));
        CHECK(stream_graph.get_edge_data(0, 1) == 50);
        CHECK(stream_graph.has_edge(1, 2));
        CHECK(stream_graph.get_edge_data(1, 2) == 100);
    }

    cout << "All graph tests passed successfully!\n";
    return 0;
}
