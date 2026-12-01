#include <iostream>
#include <fstream>
#include "task.h"

int main() {
    std::ifstream input("input.txt");

    if (input.is_open()) {
        Graph<bool, int> graph;

        graph.reader(input);

        std::string start;
        input >> start;

        Vector<PrimEdge> result = solve(graph, start);

        std::ofstream output("output.txt");
        if (output.is_open()) {
            writer(result, output);
        }
    }

    return 0;
}



