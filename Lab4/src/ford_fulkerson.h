#ifndef FORD_FULKERSON_H
#define FORD_FULKERSON_H

#include "graph.h"

#include <cstddef>
#include <string>

class FordFulkerson
{
public:
    explicit FordFulkerson(const Graph<long long, std::string> &graph);

    long long find_max_flow(const std::string &source, const std::string &sink);

private:
    Graph<long long, std::string> graph_;
    Vector<Vector<long long>> residual_capacity_;

    bool bfs(size_t source, size_t sink, Vector<long long> &parent) const;
};

#endif
