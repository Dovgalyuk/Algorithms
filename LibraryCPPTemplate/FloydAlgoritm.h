#ifndef FLOYD_H
#define FLOYD_H

#include <vector>
#include <string>
#include <limits>
#include <unordered_map>
#include "../LibraryCPPTemplate/graph.h"
#include "GraphIterator.h"


using namespace std;

struct FloydResult {
    bool found = false;
    double maxShortestDistance = 0;
    vector<string> path;
};

template <typename VL>
FloydResult findLongestShortestPath(Graph<VL, double>& g) {
    const auto& names = g.vertexNames();
    const size_t n = names.size();
    const double INF = numeric_limits<double>::max() / 4;

    vector<vector<double>> dist(n, vector<double>(n, INF));
    vector<vector<int>>    next(n, vector<int>(n, -1));

    unordered_map<string, size_t> idx;
    for (size_t i = 0; i < n; ++i) idx[names.get(i)] = i;

    for (size_t i = 0; i < n; ++i) { dist[i][i] = 0; next[i][i] = (int)i; }

    for (size_t i = 0; i < n; ++i) {
        for (auto it = beginNeighbors(g, names.get(i)); it != endNeighbors(g, names.get(i)); ++it) {
            size_t j = idx.at(it->to);
            if (it->label < dist[i][j]) { dist[i][j] = it->label; next[i][j] = (int)j; }
        }
    }

    for (size_t k = 0; k < n; ++k)
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }

    FloydResult res;
    double best = -numeric_limits<double>::lowest();
    int bi = -1, bj = -1;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = 0; j < n; ++j)
            if (i != j && dist[i][j] < INF && dist[i][j] > best) {
                best = dist[i][j]; bi = (int)i; bj = (int)j;
            }

    if (bi < 0) return res;
    res.found = true;
    res.maxShortestDistance = best;

    int cur = bi;
    res.path.push_back(names.get(cur));
    while (cur != bj) {
        int nx = next[cur][bj];
        if (nx < 0) break;
        res.path.push_back(names.get(nx));
        cur = nx;
    }
    return res;
}

#endif