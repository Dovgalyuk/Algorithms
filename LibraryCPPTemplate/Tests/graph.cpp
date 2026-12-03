#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "graph.h"


#define CHECK(cond)                                                    \
    do                                                                 \
    {                                                                  \
        if (!(cond))                                                   \
        {                                                              \
            std::cerr << "FAIL line " << __LINE__ << ": " #cond "\n";  \
            return 1;                                                  \
        }                                                              \
    } while (0)

int main()
{
    Graph<int, std::string> g;
    g.addVertex("A", "a");
    g.addVertex("B", "b");
    g.addVertex("C", "c");

    g.addEdge("A", "B", 5);
    g.addEdge("A", "C", 7);
    g.addEdge("C", "A", 8);

    CHECK(g.hasEdge("A", "B"));
    CHECK(!g.hasEdge("B", "A"));
    CHECK(g.getEdgeLabel("A", "C") == 7);

    g.setEdgeLabel("A", "C", 9);
    CHECK(g.getEdgeLabel("A", "C") == 9);

    bool thrown = false;
    try
    {
        g.getEdgeLabel("B", "A");
    }
    catch (const std::logic_error&)
    {
        thrown = true;
    }
    CHECK(thrown);

    thrown = false;
    try
    {
        g.addVertex("A");
    }
    catch (const std::invalid_argument&)
    {
        thrown = true;
    }
    CHECK(thrown);

    g.setVertexLabel("B", "bee");
    CHECK(g.getVertexLabel("B") == "bee");

    const Vector<std::string> labels = g.getVertexLabels();
    CHECK(labels.size() == 3);
    CHECK(labels.get(0) == "a");

    int neighborCount = 0;
    const auto range = g.neighbors("A");
    for (auto it = range.begin(); it != range.end(); ++it)
    {
        ++neighborCount;
        CHECK(it.name() == "B" || it.name() == "C");
    }
    CHECK(neighborCount == 2);

    g.removeEdge("A", "B");
    CHECK(!g.hasEdge("A", "B"));

    g.removeVertex("B");
    CHECK(g.size() == 2);
    CHECK(!g.hasVertex("B"));
    CHECK(g.hasEdge("A", "C"));
    CHECK(g.hasEdge("C", "A"));
    CHECK(g.getEdgeLabel("A", "C") == 9);
    CHECK(g.getEdgeLabel("C", "A") == 8);
    CHECK(g.getVertexLabel("C") == "c");

    Graph<int, int> parsed;

    std::istringstream good("2 1\nX Y\nX Y 3\n");
    CHECK(static_cast<bool>(good >> parsed));
    CHECK(parsed.size() == 2);
    CHECK(parsed.getEdgeLabel("X", "Y") == 3);

    std::istringstream bad("2 1\nX Y\nX Z 3\n");
    CHECK(!(bad >> parsed));

    Graph<int, int> grid(2, 3);
    CHECK(grid.size() == 6);
    CHECK(grid.hasEdge("0,0", "0,1"));
    CHECK(grid.hasEdge("0,1", "0,0"));
    CHECK(grid.hasEdge("0,0", "1,0"));
    CHECK(!grid.hasEdge("0,0", "1,1"));
    CHECK(!grid.hasEdge("0,2", "1,0"));

    Graph<int, int> byCount(4);
    CHECK(byCount.size() == 4);
    CHECK(byCount.hasVertex("3"));

    std::cout << "Graph tests passed\n";
    return 0;
}