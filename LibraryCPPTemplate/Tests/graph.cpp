#include <iostream>
#include <string>
#include "graph.h"

using namespace std;

int main() {
    Graph<string, int> g(3);
    g.setLabel(0, "A");
    g.setLabel(1, "B");
    g.setLabel(2, "C");

    if (g.getLabel(0) != "A" || g.size() != 3) return 1;

    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 3);

    if (!g.has_edge(0, 1) || !g.has_edge(0, 2)) return 1;
    if (g.has_edge(2, 0)) return 1;

    int count = 0;
    bool found_B = false;
    bool found_C = false;

    for (auto it = g.edges_begin(0); it != g.edges_end(0); ++it) {
        count++;
        if (it->to == 1 && it->weight == 10) found_B = true;
        if (it->to == 2 && it->weight == 5) found_C = true;
    }

    if (count != 2) 
        return 1;
    if (!found_B || !found_C) 
        return 1; 

    g.remove_edge(0, 1);
    if (g.has_edge(0, 1)) 
        return 1;

    g.remove_vertex(1);
    if (g.size() != 2 || g.getLabel(1) != "C") 
        return 1;

    cout << "Тест пройден" << endl;
    return 0;
}
