#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>
#include "graph.h"

using IntGraph = Graph<int, int>;

class DisjointSets
{
public:
    explicit DisjointSets(size_t n);

    size_t find(size_t x);

    bool unite(size_t a, size_t b);

private:
    std::vector<size_t> parent_;
    std::vector<size_t> rank_;
};

struct MstEdge
{
    std::string from;
    std::string to;
    int weight;
};

struct MstResult
{
    std::vector<MstEdge> edges;
    long long total = 0;
    bool connected = true;
};

MstResult kruskal(const IntGraph& g);
int runKruskal(std::istream& in, std::ostream& out);