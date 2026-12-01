#include <iostream>
#include <sstream>
#include "graph.h"

typedef Graph<int, int> MyGraph;

int main() {
    MyGraph graph;

    if (!graph.add_vertex("A", 10) || !graph.add_vertex("B", 20) || !graph.add_vertex("C", 30)) {
        std::cout << "graph_add_vertex error\n";
        return 1;
    }

    if (graph.add_vertex("A")) {
        std::cout << "graph_add_vertex duplicate error\n";
        return 1;
    }

    if (!graph.add_edge("A", "B", 5) || !graph.add_edge("A", "C", 7) || !graph.add_edge("B", "C", 3)) {
        std::cout << "graph_add_edge error\n";
        return 1;
    }

    if (graph.add_edge("A", "B") || graph.add_edge("A", "D")) {
        std::cout << "graph_add_edge error\n";
        return 1;
    }

    if (!graph.has_edge("A", "B") || graph.has_edge("B", "A")) {
        std::cout << "graph_has_edge error\n";
        return 1;
    }

    if (graph.get_vertex_value("A") != 10) {
        std::cout << "graph_get_vertex_value error\n";
        return 1;
    }

    if (graph.get_edge_value("A", "B") != 5) {
        std::cout << "graph_get_edge_value error\n";
        return 1;
    }

    if (!graph.set_vertex_value("A", 15) || graph.get_vertex_value("A") != 15) {
        std::cout << "graph_set_vertex_value error\n";
        return 1;
    }

    if (!graph.set_edge_value("A", "B", 10) || graph.get_edge_value("A", "B") != 10) {
        std::cout << "graph_set_edge_value error\n";
        return 1;
    }

    Vector<int> values = graph.get_vertex_values();
    Vector<std::string> names = graph.get_vertex_names();

    if (values.size() != 3 || names.size() != 3) {
        std::cout << "graph_vertex_vector error\n";
        return 1;
    }

    for (size_t i = 0; i < names.size(); i++) {
        if (values.get(i) != graph.get_vertex_value(names.get(i))) {
            std::cout << "graph_vertex_vector error\n";
            return 1;
        }
    }

    size_t count = 0;

    std::cout << "Neighbors: ";
    for (auto item = graph.neighbors("A"); item.hasNext();) {
        auto neighbor = item.next();

        if (!graph.has_edge("A", neighbor.to) || graph.get_edge_value("A", neighbor.to) != neighbor.value) {
            std::cout << "graph_iterator error\n";
            return 1;
        }

        std::cout << neighbor.to << " ";
        count++;
    }
    std::cout << "\n";

    if (count != 2 || graph.neighbors("C").hasNext()) {
        std::cout << "graph_iterator error\n";
        return 1;
    }

    if (!graph.remove_edge("A", "C") || graph.has_edge("A", "C")) {
        std::cout << "graph_remove_edge error\n";
        return 1;
    }

    if (!graph.remove_vertex("B") || graph.has_edge("A", "B") || graph.has_edge("B", "C") || graph.get_vertex_names().size() != 2) {
        std::cout << "graph_remove_vertex error\n";
        return 1;
    }

    std::istringstream input(
        "3 2\n"
        "A 10\n"
        "B 20\n"
        "C 30\n"
        "A B 5\n"
        "B C 7\n"
    );

    if (!graph.read(input) || graph.get_vertex_names().size() != 3 || graph.get_vertex_value("B") != 20 || graph.get_edge_value("A", "B") != 5 || graph.get_edge_value("B", "C") != 7) {
        std::cout << "graph_read error\n";
        return 1;
    }

    MyGraph copy(graph);

    if (!copy.has_edge("A", "B") || !copy.remove_vertex("B") || !graph.has_edge("A", "B")) {
        std::cout << "graph_copy error\n";
        return 1;
    }

    MyGraph initializedGraph(3);

    if (initializedGraph.get_vertex_names().size() != 3 || !initializedGraph.add_edge("0", "2")) {
        std::cout << "graph_constructor error\n";
        return 1;
    }

    std::cout << "Graph: \n";
    names = graph.get_vertex_names();

    for (size_t i = 0; i < names.size(); i++) {
        std::string name = names.get(i);

        std::cout << name << ": ";

        for (auto item = graph.neighbors(name); item.hasNext();) {
            auto neighbor = item.next();
            std::cout << neighbor.to << " ";
        }

        std::cout << "\n";
    }

    return 0;
}