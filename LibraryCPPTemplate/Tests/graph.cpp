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

    int count0 = 0;
    for (auto it = g.getEdges(0).begin(); it != g.getEdges(0).end(); ++it) count0++;
    if (count0 != 2) return 1;

    int count1 = 0;
    for (auto it = g.getEdges(1).begin(); it != g.getEdges(1).end(); ++it) count1++;
    if (count1 != 1) return 1;

    bool found_to_B = false;
    bool found_to_C = false;
    for (auto it = g.getEdges(0).begin(); it != g.getEdges(0).end(); ++it) {
        if (it->data.to == 1 && it->data.weight == 10)
            found_to_B = true;
        if (it->data.to == 2 && it->data.weight == 5)
            found_to_C = true;
    }

    if (!found_to_B || !found_to_C) return 1;

    cout << "Тест пройден" << endl;
    return 0;
}
