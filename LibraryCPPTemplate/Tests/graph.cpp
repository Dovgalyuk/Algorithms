#include <iostream>
#include <sstream>
#include <stdexcept>
#include "graph.h"

typedef Graph<int, int> MyGraph;

int main() {
    MyGraph graph;

    if (graph.get_vertex_names().size() != 0 || graph.get_vertex_values().size() != 0 || graph.has_edge("A", "B") || graph.neighbors("A").hasNext()) {
        std::cout << "graph_empty error\n";
        return 1;
    }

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

    if (graph.add_edge("D", "A") || graph.add_edge("D", "E") || graph.add_edge("B", "D")) {
        std::cout << "graph_add_edge nonexistent vertex error\n";
        return 1;
    }

    if (graph.get_vertex_value("D") != 0) {
        std::cout << "graph_get_vertex_value nonexistent error\n";
        return 1;
    }

    if (graph.get_edge_value("A", "D") != 0 || graph.get_edge_value("D", "A") != 0 || graph.get_edge_value("C", "A") != 0) {
        std::cout << "graph_get_edge_value nonexistent error\n";
        return 1;
    }

    if (graph.set_vertex_value("D", 100)) {
        std::cout << "graph_set_vertex_value nonexistent error\n";
        return 1;
    }

    if (graph.set_edge_value("A", "D", 100) || graph.set_edge_value("D", "A", 100) || graph.set_edge_value("C", "A", 100)) {
        std::cout << "graph_set_edge_value nonexistent error\n";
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

    if (graph.neighbors("D").hasNext()) {
        std::cout << "graph_iterator nonexistent vertex error\n";
        return 1;
    }

    auto emptyIterator = graph.neighbors("C");

    try {
        emptyIterator.next();
        std::cout << "graph_iterator empty next error\n";
        return 1;
    } catch (const std::out_of_range&) {}

    auto iterator = graph.neighbors("A");

    iterator.next();
    iterator.next();

    if (iterator.hasNext()) {
        std::cout << "graph_iterator end error\n";
        return 1;
    }

    try {
        iterator.next();
        std::cout << "graph_iterator next after end error\n";
        return 1;
    } catch (const std::out_of_range&) {}

    if (!graph.remove_edge("A", "C") || graph.has_edge("A", "C")) {
        std::cout << "graph_remove_edge error\n";
        return 1;
    }

    if (!graph.remove_vertex("B") || graph.has_edge("A", "B") || graph.has_edge("B", "C") || graph.get_vertex_names().size() != 2) {
        std::cout << "graph_remove_vertex error\n";
        return 1;
    }

    if (graph.remove_edge("A", "C") || graph.remove_edge("D", "A") || graph.remove_edge("A", "D")) {
        std::cout << "graph_remove_edge nonexistent error\n";
        return 1;
    }

    if (graph.remove_vertex("B") || graph.remove_vertex("D")) {
        std::cout << "graph_remove_vertex nonexistent error\n";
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

    std::istringstream emptyInput("");

    if (graph.read(emptyInput)) {
        std::cout << "graph_read empty input error\n";
        return 1;
    }

    std::istringstream invalidHeader("A B\n");

    if (graph.read(invalidHeader)) {
        std::cout << "graph_read invalid header error\n";
        return 1;
    }

    std::istringstream missingVertex(
        "3 0\n"
        "A 10\n"
        "B 20\n"
    );

    if (graph.read(missingVertex)) {
        std::cout << "graph_read missing vertex error\n";
        return 1;
    }

    std::istringstream missingEdge(
        "2 2\n"
        "A 10\n"
        "B 20\n"
        "A B 5\n"
    );

    if (graph.read(missingEdge)) {
        std::cout << "graph_read missing edge error\n";
        return 1;
    }

    std::istringstream duplicateVertex(
        "2 0\n"
        "A 10\n"
        "A 20\n"
    );

    if (graph.read(duplicateVertex)) {
        std::cout << "graph_read duplicate vertex error\n";
        return 1;
    }

    std::istringstream invalidVertexValue(
        "1 0\n"
        "A hello\n"
    );

    if (graph.read(invalidVertexValue)) {
        std::cout << "graph_read invalid vertex value error\n";
        return 1;
    }

    std::istringstream invalidEdgeValue(
        "2 1\n"
        "A 10\n"
        "B 20\n"
        "A B hello\n"
    );

    if (graph.read(invalidEdgeValue)) {
        std::cout << "graph_read invalid edge value error\n";
        return 1;
    }

    MyGraph copy(graph);

    if (!copy.has_edge("A", "B") || !copy.remove_vertex("B") || !graph.has_edge("A", "B")) {
        std::cout << "graph_copy error\n";
        return 1;
    }

    MyGraph assignedGraph;
    assignedGraph = graph;

    if (assignedGraph.get_vertex_names().size() != 3 || assignedGraph.get_edge_value("A", "B") != 5 || !assignedGraph.remove_vertex("B") || !graph.has_edge("A", "B")) {
        std::cout << "graph_assignment error\n";
        return 1;
    }

    MyGraph* ptr = &graph;
    *ptr = *ptr;

    if (graph.get_vertex_names().size() != 3 || graph.get_edge_value("A", "B") != 5 || graph.get_edge_value("B", "C") != 7) {
        std::cout << "graph_self_assignment error\n";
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