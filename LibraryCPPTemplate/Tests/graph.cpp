#include <iostream>
#include <sstream>
#include "graph.h"

typedef Graph<int, int> MyGraph;

int main()
{
    MyGraph *graph = new MyGraph();

    if (!graph->add_vertex(0, 10) ||
        !graph->add_vertex(1, 20) ||
        !graph->add_vertex(2, 30) ||
        !graph->add_vertex(3, 40))
    {
        std::cout << "Vertex insertion error\n";
        return 1;
    }

    if (graph->add_vertex(0, 50))
    {
        std::cout << "Duplicate vertex error\n";
        return 1;
    }

    if (!graph->add_edge(0, 1, 5) ||
        !graph->add_edge(0, 2, 3) ||
        !graph->add_edge(1, 2, 2) ||
        !graph->add_edge(2, 3, 4))
    {
        std::cout << "Edge insertion error\n";
        return 1;
    }

    if (graph->add_edge(0, 1, 10))
    {
        std::cout << "Duplicate edge error\n";
        return 1;
    }

    if (graph->add_edge(0, 4, 10))
    {
        std::cout << "Invalid vertex error\n";
        return 1;
    }

    if (!graph->edge_exists(0, 1) ||
        !graph->edge_exists(0, 2))
    {
        std::cout << "Edge existence error\n";
        return 1;
    }

    if (graph->edge_exists(1, 0))
    {
        std::cout << "Directed graph error\n";
        return 1;
    }

    if (graph->get_vertex_value(0) != 10)
    {
        std::cout << "Vertex value error\n";
        return 1;
    }

    if (!graph->set_vertex_value(0, 100) ||
        graph->get_vertex_value(0) != 100)
    {
        std::cout << "Vertex value assignment error\n";
        return 1;
    }

    if (graph->get_edge_value(0, 1) != 5)
    {
        std::cout << "Edge value error\n";
        return 1;
    }

    if (!graph->set_edge_value(0, 1, 15) ||
        graph->get_edge_value(0, 1) != 15)
    {
        std::cout << "Edge value assignment error\n";
        return 1;
    }

    Vector<int> values = graph->get_vertex_values();

    int expected[] = {100, 20, 30, 40};

    if (values.size() != 4)
    {
        std::cout << "Invalid vertex vector size\n";
        return 1;
    }

    for (size_t i = 0; i < values.size(); i++)
    {
        if (values.get(i) != expected[i])
        {
            std::cout << "Vertex vector error\n";
            return 1;
        }

        std::cout << "Vertex value: "
                  << values.get(i) << "\n";
    }

    MyGraph::Iterator it = graph->neighbors(0);

    bool found_b = false;
    bool found_c = false;
    int count = 0;

    while (it.has_next())
    {
        MyGraph::Edge edge = it.next();

        if (edge.id == 1 && edge.value == 15)
        {
            found_b = true;
        }

        if (edge.id == 2 && edge.value == 3)
        {
            found_c = true;
        }

        count++;

        std::cout << "Neighbor: "
                  << edge.id << " "
                  << edge.value << "\n";
    }

    if (!found_b || !found_c || count != 2)
    {
        std::cout << "Iterator error\n";
        return 1;
    }

    MyGraph::Iterator empty_it = graph->neighbors(3);

    if (empty_it.has_next())
    {
        std::cout << "Empty iterator error\n";
        return 1;
    }

    *graph = *graph;

    MyGraph copy(*graph);

    if (!copy.edge_exists(0, 1) ||
        copy.get_vertex_value(0) != 100)
    {
        std::cout << "Graph copy error\n";
        return 1;
    }

    copy.set_vertex_value(0, 200);
    copy.remove_edge(0, 1);

    if (graph->get_vertex_value(0) != 100 ||
        !graph->edge_exists(0, 1))
    {
        std::cout << "Graph deep copy error\n";
        return 1;
    }

    MyGraph assigned;
    assigned = *graph;

    assigned.set_edge_value(0, 1, 50);

    if (graph->get_edge_value(0, 1) != 15)
    {
        std::cout << "Graph assignment error\n";
        return 1;
    }

    if (!graph->remove_edge(0, 1) ||
        graph->edge_exists(0, 1))
    {
        std::cout << "Edge removal error\n";
        return 1;
    }

    if (graph->remove_edge(0, 1))
    {
        std::cout << "Invalid edge removal\n";
        return 1;
    }

    if (!graph->remove_vertex(2))
    {
        std::cout << "Vertex removal error\n";
        return 1;
    }

    if (graph->edge_exists(0, 2) ||
        graph->edge_exists(1, 2) ||
        graph->edge_exists(2, 3))
    {
        std::cout << "Incident edge removal error\n";
        return 1;
    }

    if (graph->get_vertex_values().size() != 3)
    {
        std::cout << "Invalid vertex count\n";
        return 1;
    }

    if (graph->remove_vertex(2))
    {
        std::cout << "Invalid vertex removal\n";
        return 1;
    }

    delete graph;

    MyGraph numbered(5);

    if (numbered.get_vertex_values().size() != 5 ||
        !numbered.add_edge(0, 4, 10))
    {
        std::cout << "Count constructor error\n";
        return 1;
    }

    MyGraph grid(3, 4);

    if (grid.get_vertex_values().size() != 12 ||
        !grid.add_edge(0, 11, 5))
    {
        std::cout << "Grid constructor error\n";
        return 1;
    }

    MyGraph input_graph;

    std::istringstream input(
        "3 2\n"
        "0 10\n"
        "1 20\n"
        "2 30\n"
        "0 1 5\n"
        "1 2 7\n"
    );

    input_graph.reader(input);

    if (input_graph.get_vertex_values().size() != 3 ||
        input_graph.get_vertex_value(0) != 10 ||
        input_graph.get_vertex_value(1) != 20 ||
        input_graph.get_vertex_value(2) != 30 ||
        !input_graph.edge_exists(0, 1) ||
        !input_graph.edge_exists(1, 2) ||
        input_graph.get_edge_value(0, 1) != 5 ||
        input_graph.get_edge_value(1, 2) != 7)
    {
        std::cout << "Graph reader error\n";
        return 1;
    }

    std::cout << "All graph tests passed\n";

    return 0;
}