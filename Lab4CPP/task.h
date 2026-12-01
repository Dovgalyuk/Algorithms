#ifndef ALGORITHMS_TASK_H
#define ALGORITHMS_TASK_H

#include <string>
#include "graph.h"
#include "vector.h"

struct PrimEdge {
    std::string from;
    std::string to;
    int weight;

    bool operator<(const PrimEdge& other) const {
        return weight < other.weight;
    }
};

Vector<PrimEdge> solve(Graph<bool, int>& graph, const std::string& start);

void writer(const Vector<PrimEdge>& result, std::ofstream& output);

#endif //ALGORITHMS_TASK_H
