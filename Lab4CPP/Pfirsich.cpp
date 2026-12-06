#include "Pfirsich.h"

#include <algorithm>
#include <iostream>
#include <numeric>

DisjointSets::DisjointSets(size_t n)
    : parent_(n), rank_(n, 0)
{
    std::iota(parent_.begin(), parent_.end(), 0);
}

size_t DisjointSets::find(size_t x)
{
    while (parent_[x] != x)
    {
        parent_[x] = parent_[parent_[x]];
        x = parent_[x];
    }
    return x;
}

bool DisjointSets::unite(size_t a, size_t b)
{
    a = find(a);
    b = find(b);
    if (a == b)
    {
        return false;
    }

    if (rank_[a] < rank_[b])
    {
        std::swap(a, b);
    }
    parent_[b] = a;

    if (rank_[a] == rank_[b])
    {
        ++rank_[a];
    }
    return true;
}

MstResult kruskal(const IntGraph& g)
{
    struct Edge
    {
        size_t u;
        size_t v;
        int weight;

        bool operator<(const Edge& other) const
        {
            return weight < other.weight;
        }
    };

    std::vector<Edge> edges;
    for (size_t u = 0; u < g.size(); ++u)
    {
        const auto range = g.neighbors(u);
        for (auto it = range.begin(); it != range.end(); ++it)
        {
            edges.push_back({ u, *it, it.edgeLabel() });
        }
    }

    std::sort(edges.begin(), edges.end());

    MstResult result;
    DisjointSets sets(g.size());
    for (const Edge& e : edges)
    {
        if (sets.unite(e.u, e.v))
        {
            result.edges.push_back({ g.nameOf(e.u), g.nameOf(e.v), e.weight });
            result.total += e.weight;
        }
    }

    result.connected = (g.size() == 0) || (result.edges.size() + 1 == g.size());
    return result;
}

int runKruskal(std::istream& in, std::ostream& out)
{
    IntGraph g;
    if (!(in >> g))
    {
        std::cerr << "Failed to read graph\n";
        return 1;
    }

    const MstResult result = kruskal(g);
    if (!result.connected)
    {
        out << "Graph is disconnected\n";
        return 0;
    }

    out << "Total weight: " << result.total << "\n";
    for (const MstEdge& e : result.edges)
    {
        out << e.from << " - " << e.to << " (" << e.weight << ")\n";
    }
    return 0;
}