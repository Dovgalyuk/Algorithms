#ifndef FORD_FULKERSON_H
#define FORD_FULKERSON_H

#include "graph.h"

#include <cstddef>
#include <string>

class FordFulkerson
{
public:
    explicit FordFulkerson(const Graph<long long, std::string> &graph);

    long long find_max_flow(size_t source_index, size_t sink_index);

private:
    Graph<long long, std::string> graph_;
    Vector<Vector<long long>> residual_capacity_;

    bool bfs(size_t source, size_t sink, Vector<long long> &parent) const;
};

#endif
