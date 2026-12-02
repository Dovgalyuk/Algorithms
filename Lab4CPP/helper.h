
#ifndef ALGORITHMS_HELPER_H
#define ALGORITHMS_HELPER_H

#include <fstream>
#include "graph.h"
#include "kruskal.h"

typedef Vector<std::string> Names;

bool reader(MyGraph& graph, Names& names, std::ifstream& inp);

void writer(MyGraph& tree, Names& names, std::ofstream& out);

#endif //ALGORITHMS_HELPER_H
