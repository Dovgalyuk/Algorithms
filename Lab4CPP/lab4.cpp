#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include "graph.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc < 2) return 1;
    ifstream fin(argv[1]);
    if (!fin) return 1;

    int n, m;
    fin >> n >> m;

    Graph<string, int> g(n);
    for (int i = 0; i < n; ++i) {
        string name;
        fin >> name;
        g.setLabel(i, name);
    }

    for (int i = 0; i < m; ++i) {
        string u, v; int w;
        fin >> u >> v >> w;
        long long ui = g.findLabel(u), vi = g.findLabel(v);
        if (ui != -1 && vi != -1) g.addEdge(ui, vi, w);
    }

    string start, end_;
    fin >> start >> end_;
    long long s = g.findLabel(start), e = g.findLabel(end_);
    if (s == -1 || e == -1) { cout << "No path\n"; return 0; }

    vector<int> dist(n, 1e9);
    vector<int> parent(n, -1);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[s] = 0;
    pq.push({0, (int)s});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == e) break;
        for (auto it = g.edges_begin(u); it != g.edges_end(u); ++it) {
            int v = it->to, w = it->weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[e] == 1e9) cout << "No path\n";
    else {
        cout << "Distance: " << dist[e] << "\nPath: ";
        vector<int> path;
        for (int cur = e; cur != -1; cur = parent[cur]) path.push_back(cur);
        for (int i = path.size() - 1; i >= 0; --i)
            cout << g.getLabel(path[i]) << (i > 0 ? " -> " : "\n");
    }
    return 0;
}
