
#ifndef ALGORITHMS_HELPER_H
#define ALGORITHMS_HELPER_H

#include <fstream>
#include "graph.h"
#include "kruskal.h"

typedef Vector<std::string> Names;

void writer(MyGraph& tree, Names& names, std::ofstream& out);

#endif //ALGORITHMS_HELPER_H
