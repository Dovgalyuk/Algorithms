#include <iostream>
#include <sstream>
#include "graph.h"

typedef Graph<int, int> MyGraph;

int main()
{
    MyGraph *graph = new MyGraph();

    if (!graph->add_vertex("A", 10) ||
        !graph->add_vertex("B", 20) ||
        !graph->add_vertex("C", 30) ||
        !graph->add_vertex("D", 40))
    {
        std::cout << "Vertex insertion error\n";
        return 1;
    }

    if (graph->add_vertex("A", 50))
    {
        std::cout << "Duplicate vertex error\n";
        return 1;
    }

    if (!graph->add_edge("A", "B", 5) ||
        !graph->add_edge("A", "C", 3) ||
        !graph->add_edge("B", "C", 2) ||
        !graph->add_edge("C", "D", 4))
    {
        std::cout << "Edge insertion error\n";
        return 1;
    }

    if (graph->add_edge("A", "B", 10))
    {
        std::cout << "Duplicate edge error\n";
        return 1;
    }

    if (graph->add_edge("A", "E", 10))
    {
        std::cout << "Invalid vertex error\n";
        return 1;
    }

    if (!graph->edge_exists("A", "B") ||
        !graph->edge_exists("A", "C"))
    {
        std::cout << "Edge existence error\n";
        return 1;
    }

    if (graph->edge_exists("B", "A"))
    {
        std::cout << "Directed graph error\n";
        return 1;
    }

    if (graph->get_vertex_value("A") != 10)
    {
        std::cout << "Vertex value error\n";
        return 1;
    }

    if (!graph->set_vertex_value("A", 100) ||
        graph->get_vertex_value("A") != 100)
    {
        std::cout << "Vertex value assignment error\n";
        return 1;
    }

    if (graph->get_edge_value("A", "B") != 5)
    {
        std::cout << "Edge value error\n";
        return 1;
    }

    if (!graph->set_edge_value("A", "B", 15) ||
        graph->get_edge_value("A", "B") != 15)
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

    MyGraph::Iterator it = graph->neighbors("A");

    bool found_b = false;
    bool found_c = false;
    int count = 0;

    while (it.has_next())
    {
        MyGraph::Edge edge = it.next();

        if (edge.v_name == "B" && edge.value == 15)
        {
            found_b = true;
        }

        if (edge.v_name == "C" && edge.value == 3)
        {
            found_c = true;
        }

        count++;

        std::cout << "Neighbor: "
                  << edge.v_name << " "
                  << edge.value << "\n";
    }

    if (!found_b || !found_c || count != 2)
    {
        std::cout << "Iterator error\n";
        return 1;
    }

    MyGraph::Iterator empty_it = graph->neighbors("D");

    if (empty_it.has_next())
    {
        std::cout << "Empty iterator error\n";
        return 1;
    }

    *graph = *graph;

    MyGraph copy(*graph);

    if (!copy.edge_exists("A", "B") ||
        copy.get_vertex_value("A") != 100)
    {
        std::cout << "Graph copy error\n";
        return 1;
    }

    copy.set_vertex_value("A", 200);
    copy.remove_edge("A", "B");

    if (graph->get_vertex_value("A") != 100 ||
        !graph->edge_exists("A", "B"))
    {
        std::cout << "Graph deep copy error\n";
        return 1;
    }

    MyGraph assigned;
    assigned = *graph;

    assigned.set_edge_value("A", "B", 50);

    if (graph->get_edge_value("A", "B") != 15)
    {
        std::cout << "Graph assignment error\n";
        return 1;
    }

    if (!graph->remove_edge("A", "B") ||
        graph->edge_exists("A", "B"))
    {
        std::cout << "Edge removal error\n";
        return 1;
    }

    if (graph->remove_edge("A", "B"))
    {
        std::cout << "Invalid edge removal\n";
        return 1;
    }

    if (!graph->remove_vertex("C"))
    {
        std::cout << "Vertex removal error\n";
        return 1;
    }

    if (graph->edge_exists("A", "C") ||
        graph->edge_exists("B", "C") ||
        graph->edge_exists("C", "D"))
    {
        std::cout << "Incident edge removal error\n";
        return 1;
    }

    if (graph->get_vertex_values().size() != 3)
    {
        std::cout << "Invalid vertex count\n";
        return 1;
    }

    if (graph->remove_vertex("C"))
    {
        std::cout << "Invalid vertex removal\n";
        return 1;
    }

    delete graph;

    MyGraph numbered(5);

    if (numbered.get_vertex_values().size() != 5 ||
        !numbered.add_edge("0", "4", 10))
    {
        std::cout << "Count constructor error\n";
        return 1;
    }

    MyGraph grid(3, 4);

    if (grid.get_vertex_values().size() != 12 ||
        !grid.add_edge("0,0", "2,3", 5))
    {
        std::cout << "Grid constructor error\n";
        return 1;
    }

    MyGraph input_graph;

    std::istringstream input(
        "3 2\n"
        "A 10\n"
        "B 20\n"
        "C 30\n"
        "A B 5\n"
        "B C 7\n"
    );

    input_graph.reader(input);

    if (input_graph.get_vertex_values().size() != 3 ||
        input_graph.get_vertex_value("A") != 10 ||
        input_graph.get_vertex_value("B") != 20 ||
        input_graph.get_vertex_value("C") != 30 ||
        !input_graph.edge_exists("A", "B") ||
        !input_graph.edge_exists("B", "C") ||
        input_graph.get_edge_value("A", "B") != 5 ||
        input_graph.get_edge_value("B", "C") != 7)
    {
        std::cout << "Graph reader error\n";
        return 1;
    }

    std::cout << "All graph tests passed\n";

    return 0;
}