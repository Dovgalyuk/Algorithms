#include "graph.h"

#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <iterator>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

#include "vector.h"

using namespace std;

using TestGraph = Graph<int, string>;

static_assert(forward_iterator<TestGraph::NeighborIterator>);

void Check(bool passed, const char* message) {
    if (!passed) {
        throw runtime_error(message);
    }
}

void TestLabelsAndEdges() {
    TestGraph graph(2);
    graph.set_vertex_label(0, "A");
    graph.set_vertex_label(1, "B");
    const Vector<string>& labels = graph.vertex_labels();
    Check(labels.size() == 2 && labels.get(0) == "A" && labels.get(1) == "B", "Invalid vertex labels");
    Check(!graph.HasEdge(0, 1), "Unexpected initial edge");

    graph.AddEdge(0, 1, 0);
    Check(graph.HasEdge(0, 1) && !graph.HasEdge(1, 0), "Invalid edge direction");
    Check(graph.edge_label(0, 1) == 0, "Zero weight lost");
    graph.set_edge_label(0, 1, -7);
    Check(graph.edge_label(0, 1) == -7, "Edge label was not changed");
    graph.RemoveEdge(0, 1);
    Check(!graph.HasEdge(0, 1), "Edge was not removed");
    try {
        graph.edge_label(0, 1);
    } catch (const bad_optional_access&) {
        return;
    }
    throw runtime_error("Missing edge has a label");
}

void TestNeighbors() {
    TestGraph graph(5);
    graph.AddEdge(1, 3, 0);
    graph.AddEdge(1, 1, 2);
    graph.AddEdge(4, 1, 5);

    const auto& neighbors = graph.neighbors(1);
    auto current = neighbors.begin();
    Check(current != neighbors.end() && *current++ == 1, "Missing loop");
    Check(current != neighbors.end() && *current == 3, "Missing neighbor");
    Check(++current == neighbors.end(), "Unexpected neighbor");

    const auto& empty = graph.neighbors(3);
    Check(empty.begin() == empty.end(), "Incoming edge counted as outgoing");
}

void TestVertices() {
    Graph<string, int> graph;
    graph.AddVertex(10);
    graph.AddVertex(20);
    graph.AddEdge(0, 1, "removed");
    Check(graph.AddVertex(30) == 2 && graph.edge_label(0, 1) == "removed", "Failed to grow matrix");
    graph.AddEdge(1, 2, "deleted");
    graph.AddEdge(0, 2, "forward");
    graph.AddEdge(2, 0, "backward");
    graph.AddEdge(2, 2, "loop");

    const auto copy = graph;
    graph.RemoveVertex(1);
    Check(graph.size() == 2 && graph.vertex_label(1) == 30, "Invalid vertex indices");
    Check(graph.edge_label(0, 1) == "forward" && graph.edge_label(1, 0) == "backward", "Invalid matrix after removal");
    Check(graph.edge_label(1, 1) == "loop", "Loop lost");
    Check(copy.size() == 3 && copy.edge_label(1, 2) == "deleted", "Copy was modified");
    graph.AddVertex(40);
    Check(!graph.HasEdge(0, 2) && !graph.HasEdge(2, 1), "New vertex retained old edges");
    graph.RemoveVertex(2);
    graph.RemoveVertex(0);
    graph.RemoveVertex(0);
    Check(graph.size() == 0 && graph.AddVertex(50) == 0, "Failed to reuse empty graph");
}

void TestInput() {
    TestGraph graph;
    istringstream valid("3 2 North West South North South 5 West North -2");
    Check(static_cast<bool>(valid >> graph), "Cannot read graph");
    Check(graph.size() == 3 && graph.vertex_label(2) == "South", "Invalid labels after input");
    Check(graph.edge_label(0, 2) == 5 && graph.edge_label(1, 0) == -2, "Invalid edges after input");

    static constexpr const char* kInvalidInputs[] = {"-1 0",          "2 -1",        "2 0 A A",
                                                     "2 1 A B A C 7", "2 1 A B A B", "2 2 A B A B 1 A B 2"};
    for (const char* text : kInvalidInputs) {
        istringstream invalid(text);
        Check(!(invalid >> graph), "Accepted invalid input");
        Check(graph.size() == 3 && graph.edge_label(0, 2) == 5, "Failed input changed graph");
    }
}

int main() {
    try {
        TestLabelsAndEdges();
        TestNeighbors();
        TestVertices();
        TestInput();
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
