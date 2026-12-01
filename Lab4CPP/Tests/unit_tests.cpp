#include <iostream>
#include <sstream>
#include <string>
#include "task.h"

bool check_edge(const PrimEdge& edge, const std::string& from, const std::string& to, int weight) {
    return edge.from == from && edge.to == to && edge.weight == weight;
}

int main() {
    int passed = 0, failed = 0;

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);

        graph.add_edge("A", "B", 5);
        graph.add_edge("B", "A", 5);

        Vector<PrimEdge> result = solve(graph, "A");

        bool is_ok = false;

        if (result.size() == 1 &&
            check_edge(result.get(0), "A", "B", 5)) {
            is_ok = true;
        }

        if (is_ok) {
            std::cout << "Test 1 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 1 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);
        graph.add_vertex("C", false);

        graph.add_edge("A", "B", 5);
        graph.add_edge("B", "A", 5);
        graph.add_edge("A", "C", 3);
        graph.add_edge("C", "A", 3);
        graph.add_edge("B", "C", 2);
        graph.add_edge("C", "B", 2);

        Vector<PrimEdge> result = solve(graph, "A");

        bool is_ok = false;

        if (result.size() == 2 &&
            check_edge(result.get(0), "A", "C", 3) &&
            check_edge(result.get(1), "C", "B", 2)) {
            is_ok = true;
        }

        if (is_ok) {
            std::cout << "Test 2 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 2 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);
        graph.add_vertex("C", false);
        graph.add_vertex("D", false);

        graph.add_edge("A", "B", 5);
        graph.add_edge("B", "A", 5);
        graph.add_edge("A", "C", 3);
        graph.add_edge("C", "A", 3);
        graph.add_edge("B", "C", 2);
        graph.add_edge("C", "B", 2);
        graph.add_edge("B", "D", 7);
        graph.add_edge("D", "B", 7);
        graph.add_edge("C", "D", 4);
        graph.add_edge("D", "C", 4);

        Vector<PrimEdge> result = solve(graph, "A");

        bool is_ok = false;

        if (result.size() == 3 &&
            check_edge(result.get(0), "A", "C", 3) &&
            check_edge(result.get(1), "C", "B", 2) &&
            check_edge(result.get(2), "C", "D", 4)) {
            is_ok = true;
        }

        if (!graph.get_vertex_value("A") ||
            !graph.get_vertex_value("B") ||
            !graph.get_vertex_value("C") ||
            !graph.get_vertex_value("D")) {
            is_ok = false;
        }

        if (is_ok) {
            std::cout << "Test 3 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 3 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);

        Vector<PrimEdge> result = solve(graph, "A");

        if (result.size() == 0 &&
            graph.get_vertex_value("A")) {
            std::cout << "Test 4 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 4 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);
        graph.add_vertex("C", false);

        graph.add_edge("A", "B", 5);
        graph.add_edge("B", "A", 5);

        Vector<PrimEdge> result = solve(graph, "A");

        bool is_ok = false;

        if (result.size() == 1 &&
            check_edge(result.get(0), "A", "B", 5) &&
            !graph.get_vertex_value("C")) {
            is_ok = true;
        }

        if (is_ok) {
            std::cout << "Test 5 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 5 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);
        graph.add_vertex("C", false);

        graph.add_edge("A", "B", -5);
        graph.add_edge("B", "A", -5);
        graph.add_edge("A", "C", 4);
        graph.add_edge("C", "A", 4);
        graph.add_edge("B", "C", 0);
        graph.add_edge("C", "B", 0);

        Vector<PrimEdge> result = solve(graph, "A");

        bool is_ok = false;

        if (result.size() == 2 &&
            check_edge(result.get(0), "A", "B", -5) &&
            check_edge(result.get(1), "B", "C", 0)) {
            is_ok = true;
        }

        if (is_ok) {
            std::cout << "Test 6 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 6 solve failed\n";
            failed++;
        }
    }

    {
        Graph<bool, int> graph;

        graph.add_vertex("A", false);
        graph.add_vertex("B", false);
        graph.add_vertex("C", false);

        graph.add_edge("A", "B", 1);
        graph.add_edge("B", "A", 1);
        graph.add_edge("A", "C", 1);
        graph.add_edge("C", "A", 1);
        graph.add_edge("B", "C", 1);
        graph.add_edge("C", "B", 1);

        Vector<PrimEdge> result = solve(graph, "A");

        if (result.size() == 2 &&
            result.get(0).weight == 1 &&
            result.get(1).weight == 1 &&
            graph.get_vertex_value("A") &&
            graph.get_vertex_value("B") &&
            graph.get_vertex_value("C")) {
            std::cout << "Test 7 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 7 solve failed\n";
            failed++;
        }
    }

    {
        Vector<PrimEdge> result;

        PrimEdge first;
        first.from = "A";
        first.to = "C";
        first.weight = 3;

        PrimEdge second;
        second.from = "C";
        second.to = "B";
        second.weight = 2;

        result.set(0, first);
        result.set(1, second);

        std::ostringstream output;

        writer(result, output);

        std::string expected =
            "A C 3\n"
            "C B 2\n";

        if (output.str() == expected) {
            std::cout << "Test 8 writer passed\n";
            passed++;
        } else {
            std::cout << "Test 8 writer failed\n";
            failed++;
        }
    }

    {
        Vector<PrimEdge> result;

        std::ostringstream output;

        writer(result, output);

        if (output.str().empty()) {
            std::cout << "Test 9 writer passed\n";
            passed++;
        } else {
            std::cout << "Test 9 writer failed\n";
            failed++;
        }
    }

    std::cout << "Tests passed: " << passed << '\n';
    std::cout << "Tests failed: " << failed << '\n';

    return failed != 0;
}