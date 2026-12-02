#include <iostream>
#include <sstream>
#include <string>
#include "task.h"

bool check_edge(const PrimEdge& edge, size_t from, size_t to, int weight) {
    return edge.from == from && edge.to == to && edge.weight == weight;
}

int main() {
    int passed = 0, failed = 0;

    {
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);

        graph.add_edge(0, 1, 5);
        graph.add_edge(1, 0, 5);

        VectorPrim result = solve(graph, 0);

        bool is_ok = false;

        if (result.size() == 1 &&
            check_edge(result.get(0), 0, 1, 5)) {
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
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);
        graph.add_vertex(2, false);

        graph.add_edge(0, 1, 5);
        graph.add_edge(1, 0, 5);
        graph.add_edge(0, 2, 3);
        graph.add_edge(2, 0, 3);
        graph.add_edge(1, 2, 2);
        graph.add_edge(2, 1, 2);

        VectorPrim result = solve(graph, 0);

        bool is_ok = false;

        if (result.size() == 2 &&
            check_edge(result.get(0), 0, 2, 3) &&
            check_edge(result.get(1), 2, 1, 2)) {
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
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);
        graph.add_vertex(2, false);
        graph.add_vertex(3, false);

        graph.add_edge(0, 1, 5);
        graph.add_edge(1, 0, 5);
        graph.add_edge(0, 2, 3);
        graph.add_edge(2, 0, 3);
        graph.add_edge(1, 2, 2);
        graph.add_edge(2, 1, 2);
        graph.add_edge(1, 3, 7);
        graph.add_edge(3, 1, 7);
        graph.add_edge(2, 3, 4);
        graph.add_edge(3, 2, 4);

        VectorPrim result = solve(graph, 0);

        bool is_ok = false;

        if (result.size() == 3 &&
            check_edge(result.get(0), 0, 2, 3) &&
            check_edge(result.get(1), 2, 1, 2) &&
            check_edge(result.get(2), 2, 3, 4)) {
            is_ok = true;
        }

        if (!graph.get_vertex_value(0) ||
            !graph.get_vertex_value(1) ||
            !graph.get_vertex_value(2) ||
            !graph.get_vertex_value(3)) {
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
        GraphPrim graph;

        graph.add_vertex(0, false);

        VectorPrim result = solve(graph, 0);

        if (result.size() == 0 &&
            graph.get_vertex_value(0)) {
            std::cout << "Test 4 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 4 solve failed\n";
            failed++;
        }
    }

    {
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);
        graph.add_vertex(2, false);

        graph.add_edge(0, 1, 5);
        graph.add_edge(1, 0, 5);

        VectorPrim result = solve(graph, 0);

        bool is_ok = false;

        if (result.size() == 1 &&
            check_edge(result.get(0), 0, 1, 5) &&
            !graph.get_vertex_value(2)) {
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
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);
        graph.add_vertex(2, false);

        graph.add_edge(0, 1, -5);
        graph.add_edge(1, 0, -5);
        graph.add_edge(0, 2, 4);
        graph.add_edge(2, 0, 4);
        graph.add_edge(1, 2, 0);
        graph.add_edge(2, 1, 0);

        VectorPrim result = solve(graph, 0);

        bool is_ok = false;

        if (result.size() == 2 &&
            check_edge(result.get(0), 0, 1, -5) &&
            check_edge(result.get(1), 1, 2, 0)) {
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
        GraphPrim graph;

        graph.add_vertex(0, false);
        graph.add_vertex(1, false);
        graph.add_vertex(2, false);

        graph.add_edge(0, 1, 1);
        graph.add_edge(1, 0, 1);
        graph.add_edge(0, 2, 1);
        graph.add_edge(2, 0, 1);
        graph.add_edge(1, 2, 1);
        graph.add_edge(2, 1, 1);

        VectorPrim result = solve(graph, 0);

        if (result.size() == 2 &&
            result.get(0).weight == 1 &&
            result.get(1).weight == 1 &&
            graph.get_vertex_value(0) &&
            graph.get_vertex_value(1) &&
            graph.get_vertex_value(2)) {
            std::cout << "Test 7 solve passed\n";
            passed++;
        } else {
            std::cout << "Test 7 solve failed\n";
            failed++;
        }
    }

    {
        VectorPrim result;
        VectorString names;

        names.set(0, "A");
        names.set(1, "B");
        names.set(2, "C");

        PrimEdge first;
        first.from = 0;
        first.to = 2;
        first.weight = 3;

        PrimEdge second;
        second.from = 2;
        second.to = 1;
        second.weight = 2;

        result.set(0, first);
        result.set(1, second);

        std::ostringstream output;

        writer(result, names, output);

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
        VectorPrim result;
        VectorString names;

        std::ostringstream output;

        writer(result, names, output);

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