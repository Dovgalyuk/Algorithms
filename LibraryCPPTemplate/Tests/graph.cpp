#include <iostream>
#include <cassert>
#include <string>
#include "graph.h"
using namespace std;

int main() {
    Graph<string, int> g(3);

    g.setLabel(0, "A");
    g.setLabel(1, "B");
    g.setLabel(2, "C");

    assert(g.getLabel(0) == "A");
    assert(g.getLabel(1) == "B");
    assert(g.getLabel(2) == "C");
    assert(g.size() == 3);

    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 3);

    int count0 = 0;
    for (auto it = g.getEdges(0).begin(); it != g.getEdges(0).end(); ++it) 
        count0++;
    
    assert(count0 == 2);

    int count1 = 0;
    for (auto it = g.getEdges(1).begin(); it != g.getEdges(1).end(); ++it) 
        count1++;
    
    assert(count1 == 1);

    int count2 = 0;
    for (auto it = g.getEdges(2).begin(); it != g.getEdges(2).end(); ++it) 
        count2++;
    
    assert(count2 == 0);

    bool found_to_B = false;
    bool found_to_C = false;
    for (auto it = g.getEdges(0).begin(); it != g.getEdges(0).end(); ++it) {
        if (it->data.to == 1 && it->data.weight == 10) 
            found_to_B = true;

        if (it->data.to == 2 && it->data.weight == 5) 
            found_to_C = true;
    }

    assert(found_to_B);
    assert(found_to_C);

    cout << "Тест пройден" << endl;
    return 0;
}
