#include <iostream>
#include <string>
#include <fstream>
#include "task.h"

int main() {
    std::ifstream input("input.txt");

    if (input.is_open()) {
        GraphPrim graph;
        VectorString names;

        reader(graph, names, input);

        std::string start;
        input >> start;

        int id = find_id(names, start);
        if (id == -1) {
            return 1;
        }

        VectorPrim result = solve(graph, id);

        std::ofstream output("output.txt");
        if (output.is_open()) {
            writer(result, names, output);
        }
    }

    return 0;
}



