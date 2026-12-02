
#ifndef ALGORITHMS_KRUSKAL_H
#define ALGORITHMS_KRUSKAL_H

#include "graph.h"

typedef Graph<int, int> MyGraph;

struct WeightedEdge;

bool kruskal(MyGraph& graph, MyGraph& tree);

#endif //ALGORITHMS_KRUSKAL_H
