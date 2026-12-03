#ifndef ALGORITHMS_TASK_H
#define ALGORITHMS_TASK_H

#include <string>
#include "graph.h"
#include "vector.h"
#include "priorityQueue.h"

struct PrimEdge {
    size_t from;
    size_t to;
    int weight;

    bool operator<(const PrimEdge& other) const {
        return weight < other.weight;
    }
};

using GraphPrim = Graph<bool, int>;
using VectorPrim = Vector<PrimEdge>;
using VectorString = Vector<std::string>;
using PrQueue = PriorityQueue<PrimEdge>;

int find_id(const VectorString& names, const std::string& name);

VectorPrim solve(GraphPrim& graph, size_t start);

void reader(GraphPrim& graph, VectorString& names, std::istream& input);
void writer(const VectorPrim& result, const VectorString& names, std::ostream& output);

#endif //ALGORITHMS_TASK_H
