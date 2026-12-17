#include <iostream>
#include <sstream>
#include <string>
#include "../graph.h"
#include "../GraphIterator.h"
#include "../FloydAlgoritm.h"

using namespace std;

static int failures = 0;

#define CHECK(cond, msg)                                                  \
    do {                                                                  \
        if (!(cond)) {                                                    \
            cerr << "FAIL: " << msg << " (" << __LINE__ << ")\n";         \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

static void test_resize() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");

    g.resize(5);
    CHECK(g.vertexCount() == 5, "resize up: count 5");
    CHECK(g.hasVertex("v2"), "resize up: v2 created");
    CHECK(g.hasVertex("v4"), "resize up: v4 created");

    g.resize(2);
    CHECK(g.vertexCount() == 2, "resize down: count 2");
    CHECK(g.hasVertex("A"), "resize down: A kept");
    CHECK(!g.hasVertex("v2"), "resize down: v2 removed");
}

static void test_remove_vertex() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    g.addEdge("A", "B", 1);
    g.addEdge("B", "C", 2);
    g.addEdge("C", "B", 3);

    g.removeVertex("B");
    CHECK(g.vertexCount() == 2, "removeVertex: count 2");
    CHECK(!g.hasVertex("B"), "removeVertex: B gone");
    CHECK(!g.hasEdge("A", "B"), "removeVertex: A->B gone");
    CHECK(!g.hasEdge("B", "C"), "removeVertex: B->C gone");
    CHECK(!g.hasEdge("C", "B"), "removeVertex: C->B gone");
}


static void test_remove_edge() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addEdge("A", "B", 5);

    CHECK(g.hasEdge("A", "B"), "hasEdge before remove");
    g.removeEdge("A", "B");
    CHECK(!g.hasEdge("A", "B"), "hasEdge after remove");

    bool threw = false;
    try { g.removeEdge("A", "B"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "removeEdge on missing throws");
}

static void test_has_queries() {
    Graph<string, double> g;
    g.addVertex("A");

    CHECK(g.hasVertex("A"), "hasVertex A");
    CHECK(!g.hasVertex("Z"), "hasVertex Z false");
    CHECK(!g.hasEdge("A", "Z"), "hasEdge with missing vertex false");
}

static void test_set_labels() {
    Graph<string, double> g;
    g.addVertex("A", "old");
    g.addVertex("B", "x");
    g.addEdge("A", "B", 1.0);

    g.setVertexLabel("A", "new");
    CHECK(g.getVertexLabel("A") == "new", "setVertexLabel");

    g.setEdgeLabel("A", "B", 9.5);
    CHECK(g.getEdgeLabel("A", "B") == 9.5, "setEdgeLabel");

    bool threw = false;
    try { g.setVertexLabel("Z", "x"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "setVertexLabel on missing throws");
}

static void test_all_vertex_labels() {
    Graph<string, double> g;
    g.addVertex("A", "x");
    g.addVertex("B", "y");
    g.addVertex("C", "z");

    auto labels = g.getAllVertexLabels();
    CHECK(labels.size() == 3, "labels size 3");
    CHECK(labels.get(0) == "x", "label[0]");
    CHECK(labels.get(1) == "y", "label[1]");
    CHECK(labels.get(2) == "z", "label[2]");
}

static void test_duplicate_vertex() {
    Graph<string, double> g;
    g.addVertex("A");

    bool threw = false;
    try { g.addVertex("A"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "duplicate vertex throws");
}

static void test_missing_throws() {
    Graph<string, double> g;
    g.addVertex("A");

    bool threw = false;
    try { g.getVertexLabel("Z"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "getVertexLabel on missing throws");

    threw = false;
    try { g.getEdgeLabel("A", "Z"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "getEdgeLabel on missing throws");

    threw = false;
    try { g.neighbors("Z"); }
    catch (const GraphException&) { threw = true; }
    CHECK(threw, "neighbors on missing throws");
}

static void test_iterator() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    g.addVertex("D");
    g.addEdge("A", "B", 1);
    g.addEdge("A", "C", 2);
    g.addEdge("A", "D", 3);

    int count = 0;
    double sum = 0;
    for (auto it = beginNeighbors(g, "A"); it != endNeighbors(g, "A"); ++it) {
        ++count;
        sum += it->label;
    }
    CHECK(count == 3, "iterator: 3 neighbors");
    CHECK(sum == 6.0, "iterator: sum == 6");

    count = 0;
    for (auto it = beginNeighbors(g, "B"); it != endNeighbors(g, "B"); ++it)
        ++count;
    CHECK(count == 0, "iterator: B has no outgoing");
}

static void test_write_read_roundtrip() {
    Graph<string, double> g;
    g.addVertex("A", "la");
    g.addVertex("B", "lb");
    g.addEdge("A", "B", 7.5);

    ostringstream out;
    g.writeTo(out);

    Graph<string, double> g2;
    istringstream in(out.str());
    g2.readFrom(in);

    CHECK(g2.vertexCount() == 2, "roundtrip: 2 vertices");
    CHECK(g2.getVertexLabel("A") == "la", "roundtrip: label A");
    CHECK(g2.hasEdge("A", "B"), "roundtrip: edge A->B");
    CHECK(g2.getEdgeLabel("A", "B") == 7.5, "roundtrip: label A->B");
}

static void test_int_edge_label() {
    Graph<string, int> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addEdge("A", "B", 42);

    CHECK(g.getEdgeLabel("A", "B") == 42, "int edge label");
}

static void test_negative_weights() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    g.addEdge("A", "B", -2);
    g.addEdge("B", "C", -3);

    auto res = findLongestShortestPath(g);
    CHECK(res.found, "negative: found");
    CHECK(res.maxShortestDistance == -2.0 ||
          res.maxShortestDistance == -5.0,
          "negative: some path found");
}
static void test_adjacency_matrix() {
    Graph<string, double> g;
    g.addVertex("A");
    g.addVertex("B");
    g.addVertex("C");
    g.addEdge("A", "B", 5);
    g.addEdge("B", "C", 3);

    auto m = g.adjacencyMatrix();
    CHECK(m.size() == 3, "matrix: 3x3");
    CHECK(m.get(0).get(1) == 5, "matrix: A->B = 5");
    CHECK(m.get(1).get(2) == 3, "matrix: B->C = 3");
    CHECK(m.get(0).get(2) == 0, "matrix: A->C = 0 (no edge)");
    CHECK(m.get(0).get(0) == 0, "matrix: A->A = 0 (diagonal)");
}

int main() {
    test_resize();
    test_remove_vertex();
    test_remove_edge();
    test_has_queries();
    test_set_labels();
    test_all_vertex_labels();
    test_duplicate_vertex();
    test_missing_throws();
    test_iterator();
    test_write_read_roundtrip();
    test_int_edge_label();
    test_negative_weights();
    test_adjacency_matrix();

    if (failures == 0) {
        cout << "All graph API tests passed.\n";
        return 0;
    }
    cerr << failures << " test(s) failed.\n";
    return 1;
}