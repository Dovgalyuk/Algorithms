#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "graph.h"

typedef Graph<int, int> MyGraph;
typedef Vector<int> Names;
typedef Vector<std::string> StringNames;

int main() {
    MyGraph graph;

    if (graph.size() != 0 || graph.id_limit() != 0 || graph.get_vertex_values().size() != 0 || graph.has_vertex(0) || graph.has_edge(0, 1) || graph.neighbors(0).hasNext()) {
        std::cout << "graph_empty error\n";
        return 1;
    }

    MyGraph::id a = graph.add_vertex(10);
    MyGraph::id b = graph.add_vertex(20);
    MyGraph::id c = graph.add_vertex(30);

    MyGraph::id d = 3;
    MyGraph::id e = 4;

    if (a != 0 || b != 1 || c != 2 || graph.size() != 3 || graph.id_limit() != 3 || !graph.has_vertex(a) || !graph.has_vertex(b) || !graph.has_vertex(c)) {
        std::cout << "graph_add_vertex error\n";
        return 1;
    }

    if (!graph.add_edge(a, b, 5) || !graph.add_edge(a, c, 7) || !graph.add_edge(b, c, 3)) {
        std::cout << "graph_add_edge error\n";
        return 1;
    }

    if (graph.add_edge(a, b) || graph.add_edge(a, d)) {
        std::cout << "graph_add_edge error\n";
        return 1;
    }

    if (graph.add_edge(d, a) || graph.add_edge(d, e) || graph.add_edge(b, d)) {
        std::cout << "graph_add_edge nonexistent vertex error\n";
        return 1;
    }

    if (graph.get_vertex_value(d) != 0) {
        std::cout << "graph_get_vertex_value nonexistent error\n";
        return 1;
    }

    if (graph.get_edge_value(a, d) != 0 || graph.get_edge_value(d, a) != 0 || graph.get_edge_value(c, a) != 0) {
        std::cout << "graph_get_edge_value nonexistent error\n";
        return 1;
    }

    if (graph.set_vertex_value(d, 100)) {
        std::cout << "graph_set_vertex_value nonexistent error\n";
        return 1;
    }

    if (graph.set_edge_value(a, d, 100) || graph.set_edge_value(d, a, 100) || graph.set_edge_value(c, a, 100)) {
        std::cout << "graph_set_edge_value nonexistent error\n";
        return 1;
    }

    if (!graph.has_edge(a, b) || graph.has_edge(b, a)) {
        std::cout << "graph_has_edge error\n";
        return 1;
    }

    if (graph.get_vertex_value(a) != 10) {
        std::cout << "graph_get_vertex_value error\n";
        return 1;
    }

    if (graph.get_edge_value(a, b) != 5) {
        std::cout << "graph_get_edge_value error\n";
        return 1;
    }

    if (!graph.set_vertex_value(a, 15) || graph.get_vertex_value(a) != 15) {
        std::cout << "graph_set_vertex_value error\n";
        return 1;
    }

    if (!graph.set_edge_value(a, b, 10) || graph.get_edge_value(a, b) != 10) {
        std::cout << "graph_set_edge_value error\n";
        return 1;
    }

    Vector<int> values = graph.get_vertex_values();

    if (values.size() != 3) {
        std::cout << "graph_vertex_vector error\n";
        return 1;
    }

    for (size_t i = 0; i < values.size(); i++) {
        if (values.get(i) != graph.get_vertex_value(i)) {
            std::cout << "graph_vertex_vector error\n";
            return 1;
        }
    }

    size_t count = 0;

    std::cout << "Neighbors: ";

    for (auto item = graph.neighbors(a); item.hasNext();) {
        auto neighbor = item.next();

        if (!graph.has_edge(a, neighbor.to) || graph.get_edge_value(a, neighbor.to) != neighbor.value) {
            std::cout << "graph_iterator error\n";
            return 1;
        }

        std::cout << neighbor.to << " ";
        count++;
    }

    std::cout << "\n";

    if (count != 2 || graph.neighbors(c).hasNext()) {
        std::cout << "graph_iterator error\n";
        return 1;
    }

    if (graph.neighbors(d).hasNext()) {
        std::cout << "graph_iterator nonexistent vertex error\n";
        return 1;
    }

    auto emptyIterator = graph.neighbors(c);

    try {
        emptyIterator.next();
        std::cout << "graph_iterator empty next error\n";
        return 1;
    } catch (const std::out_of_range&) {}

    auto iterator = graph.neighbors(a);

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

    if (!graph.remove_edge(a, c) || graph.has_edge(a, c)) {
        std::cout << "graph_remove_edge error\n";
        return 1;
    }

    if (!graph.add_edge(c, b, 8) || !graph.add_edge(b, b, 9) || !graph.add_edge(a, a, 11)) {
        std::cout << "graph_add_edge before removal error\n";
        return 1;
    }

    if (!graph.remove_vertex(b) || graph.has_vertex(b) || graph.has_edge(a, b) || graph.has_edge(b, c) || graph.has_edge(c, b) || graph.has_edge(b, b) || graph.neighbors(b).hasNext() || !graph.has_edge(a, a) || graph.get_edge_value(a, a) != 11 || graph.size() != 2 || graph.id_limit() != 3) {
        std::cout << "graph_remove_vertex error\n";
        return 1;
    }

    if (!graph.has_vertex(a) || !graph.has_vertex(c) || graph.get_vertex_value(a) != 15 || graph.get_vertex_value(c) != 30) {
        std::cout << "graph_vertex_id stability error\n";
        return 1;
    }

    if (graph.add_edge(a, b) || graph.add_edge(b, c) || graph.set_vertex_value(b, 100) || graph.get_vertex_value(b) != 0 || graph.set_edge_value(a, b, 100) || graph.set_edge_value(b, c, 100)) {
        std::cout << "graph_inactive vertex error\n";
        return 1;
    }

    values = graph.get_vertex_values();

    if (values.size() != 2 || values.get(0) != 15 || values.get(1) != 30) {
        std::cout << "graph_vertex_vector after removal error\n";
        return 1;
    }

    if (graph.remove_edge(a, c) || graph.remove_edge(d, a) || graph.remove_edge(a, d) || graph.remove_edge(a, b) || graph.remove_edge(b, c)) {
        std::cout << "graph_remove_edge nonexistent error\n";
        return 1;
    }

    if (graph.remove_vertex(b) || graph.remove_vertex(d) || graph.size() != 2) {
        std::cout << "graph_remove_vertex nonexistent error\n";
        return 1;
    }

    MyGraph::id newId = graph.add_vertex(40);

    if (newId != 3 || graph.size() != 3 || graph.id_limit() != 4 || graph.has_vertex(b) || !graph.has_vertex(newId) || graph.get_vertex_value(newId) != 40 || !graph.has_edge(a, a)) {
        std::cout << "graph_add_vertex after removal error\n";
        return 1;
    }

    MyGraph::id anotherId = graph.add_vertex(40);

    if (anotherId != 4 || graph.size() != 4 || graph.id_limit() != 5 || graph.has_vertex(b) || graph.get_vertex_value(newId) != 40 || graph.get_vertex_value(anotherId) != 40 || graph.get_edge_value(a, a) != 11) {
        std::cout << "graph_add_vertex equal value error\n";
        return 1;
    }

    Names names;

    std::istringstream input(
        "3 2\n"
        "0 10\n"
        "1 20\n"
        "2 30\n"
        "0 1 5\n"
        "1 2 7\n"
    );

    if (!graph.read(input, names) || graph.size() != 3 || graph.id_limit() != 3 || names.size() != 3 || names.get(0) != 0 || names.get(1) != 1 || names.get(2) != 2 || !graph.has_vertex(b) || graph.has_vertex(newId) || graph.has_vertex(anotherId) || graph.has_edge(a, a) || graph.get_vertex_value(b) != 20 || graph.get_edge_value(a, b) != 5 || graph.get_edge_value(b, c) != 7) {
        std::cout << "graph_read error\n";
        return 1;
    }

    std::istringstream emptyInput("");

    if (graph.read(emptyInput, names)) {
        std::cout << "graph_read empty input error\n";
        return 1;
    }

    std::istringstream invalidHeader("A B\n");

    if (graph.read(invalidHeader, names)) {
        std::cout << "graph_read invalid header error\n";
        return 1;
    }

    std::istringstream negativeVertexCount("-1 0\n");

    if (graph.read(negativeVertexCount, names)) {
        std::cout << "graph_read negative vertex count error\n";
        return 1;
    }

    std::istringstream negativeEdgeCount("0 -1\n");

    if (graph.read(negativeEdgeCount, names)) {
        std::cout << "graph_read negative edge count error\n";
        return 1;
    }

    std::istringstream missingVertex(
        "3 0\n"
        "0 10\n"
        "1 20\n"
    );

    if (graph.read(missingVertex, names)) {
        std::cout << "graph_read missing vertex error\n";
        return 1;
    }

    std::istringstream missingEdge(
        "2 2\n"
        "0 10\n"
        "1 20\n"
        "0 1 5\n"
    );

    if (graph.read(missingEdge, names)) {
        std::cout << "graph_read missing edge error\n";
        return 1;
    }

    std::istringstream duplicateEdge(
        "2 2\n"
        "0 10\n"
        "1 20\n"
        "0 1 5\n"
        "0 1 7\n"
    );

    if (graph.read(duplicateEdge, names)) {
        std::cout << "graph_read duplicate edge error\n";
        return 1;
    }

    std::istringstream invalidVertexValue(
        "1 0\n"
        "0 hello\n"
    );

    if (graph.read(invalidVertexValue, names)) {
        std::cout << "graph_read invalid vertex value error\n";
        return 1;
    }

    std::istringstream invalidEdgeValue(
        "2 1\n"
        "0 10\n"
        "1 20\n"
        "0 1 hello\n"
    );

    if (graph.read(invalidEdgeValue, names)) {
        std::cout << "graph_read invalid edge value error\n";
        return 1;
    }

    std::istringstream negativeId(
        "2 1\n"
        "0 10\n"
        "1 20\n"
        "-1 0 5\n"
    );

    if (graph.read(negativeId, names)) {
        std::cout << "graph_read negative unknown name error\n";
        return 1;
    }

    std::istringstream invalidId(
        "2 1\n"
        "0 10\n"
        "1 20\n"
        "0 2 5\n"
    );

    if (graph.read(invalidId, names)) {
        std::cout << "graph_read invalid id error\n";
        return 1;
    }

    std::istringstream duplicateName(
        "2 0\n"
        "0 10\n"
        "0 20\n"
    );

    if (graph.read(duplicateName, names)) {
        std::cout << "graph_read duplicate name error\n";
        return 1;
    }

    if (graph.size() != 3 || graph.id_limit() != 3 || names.size() != 3 || names.get(0) != 0 || names.get(1) != 1 || names.get(2) != 2 || graph.get_vertex_value(a) != 10 || graph.get_vertex_value(b) != 20 || graph.get_vertex_value(c) != 30 || graph.get_edge_value(a, b) != 5 || graph.get_edge_value(b, c) != 7) {
        std::cout << "graph_read state preservation error\n";
        return 1;
    }

    MyGraph numericGraph;
    Names numericNames;

    std::istringstream numericInput(
        "3 2\n"
        "100 10\n"
        "500 20\n"
        "-7 30\n"
        "100 500 5\n"
        "500 -7 7\n"
    );

    if (!numericGraph.read(numericInput, numericNames) || numericGraph.size() != 3 || numericGraph.id_limit() != 3 || numericNames.size() != 3 || numericNames.get(0) != 100 || numericNames.get(1) != 500 || numericNames.get(2) != -7 || numericGraph.get_vertex_value(0) != 10 || numericGraph.get_vertex_value(1) != 20 || numericGraph.get_vertex_value(2) != 30 || numericGraph.get_edge_value(0, 1) != 5 || numericGraph.get_edge_value(1, 2) != 7) {
        std::cout << "graph_read numeric names error\n";
        return 1;
    }

    MyGraph stringGraph;
    StringNames stringNames;

    std::istringstream stringInput(
        "3 2\n"
        "A 10\n"
        "B 20\n"
        "C 30\n"
        "A B 5\n"
        "B C 7\n"
    );

    if (!stringGraph.read(stringInput, stringNames) || stringGraph.size() != 3 || stringGraph.id_limit() != 3 || stringNames.size() != 3 || stringNames.get(0) != "A" || stringNames.get(1) != "B" || stringNames.get(2) != "C" || stringGraph.get_vertex_value(0) != 10 || stringGraph.get_vertex_value(1) != 20 || stringGraph.get_vertex_value(2) != 30 || stringGraph.get_edge_value(0, 1) != 5 || stringGraph.get_edge_value(1, 2) != 7) {
        std::cout << "graph_read string names error\n";
        return 1;
    }

    MyGraph copy(graph);

    if (!copy.has_edge(a, b) || !copy.remove_vertex(b) || copy.size() != 2 || graph.size() != 3 || !graph.has_edge(a, b)) {
        std::cout << "graph_copy error\n";
        return 1;
    }

    MyGraph assignedGraph;
    assignedGraph = graph;

    if (assignedGraph.size() != 3 || assignedGraph.get_edge_value(a, b) != 5 || !assignedGraph.remove_vertex(b) || assignedGraph.size() != 2 || graph.size() != 3 || !graph.has_edge(a, b)) {
        std::cout << "graph_assignment error\n";
        return 1;
    }

    MyGraph* ptr = &graph;
    *ptr = *ptr;

    if (graph.size() != 3 || graph.id_limit() != 3 || graph.get_edge_value(a, b) != 5 || graph.get_edge_value(b, c) != 7) {
        std::cout << "graph_self_assignment error\n";
        return 1;
    }

    MyGraph initializedGraph(3);

    if (initializedGraph.size() != 3 || initializedGraph.id_limit() != 3 || !initializedGraph.has_vertex(0) || !initializedGraph.has_vertex(1) || !initializedGraph.has_vertex(2) || initializedGraph.has_vertex(3) || initializedGraph.get_vertex_value(0) != 0 || !initializedGraph.add_edge(0, 2)) {
        std::cout << "graph_constructor error\n";
        return 1;
    }

    MyGraph singleGraph(1);

    if (!singleGraph.add_edge(0, 0, 5) || !singleGraph.remove_vertex(0) || singleGraph.size() != 0 || singleGraph.id_limit() != 1 || singleGraph.has_vertex(0) || singleGraph.get_vertex_values().size() != 0 || singleGraph.neighbors(0).hasNext()) {
        std::cout << "graph_remove last vertex error\n";
        return 1;
    }

    std::istringstream emptyGraphInput("0 0\n");

    if (!singleGraph.read(emptyGraphInput, names) || singleGraph.size() != 0 || singleGraph.id_limit() != 0 || names.size() != 0) {
        std::cout << "graph_read empty graph error\n";
        return 1;
    }

    std::cout << "Graph: \n";

    for (size_t i = 0; i < graph.id_limit(); i++) {
        if (!graph.has_vertex(i)) continue;

        std::cout << i << ": ";

        for (auto item = graph.neighbors(i); item.hasNext();) {
            auto neighbor = item.next();
            std::cout << neighbor.to << " ";
        }

        std::cout << "\n";
    }

    return 0;
}