#include <fstream>

#include "helper.h"
#include "kruskal.h"

int main() {
    std::ifstream input("input.txt");
    std::ofstream output("output.txt");

    if (!input || !output) return -1;

    MyGraph graph, tree;
    Names names;

    if (!graph.read(input, names)) return -1;

    if (kruskal(graph, tree)) writer(tree, names, output);

    else output << -1 << "\n";

    input.close();
    output.close();
    return 0;
}