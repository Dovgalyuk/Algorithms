#include <iostream>
#include <sstream>
#include <string>

#include "graph.h"
using namespace std;

typedef Graph<string, int> MyGraph;

int main()
{
    MyGraph g(3);
    if (g.vertexCount() != 3)
    {
        cout << "Invalid initial vertexCount\n";
        return 1;
    }

    g.setVertexLabel(0, "A");
    g.setVertexLabel(1, "B");
    g.setVertexLabel(2, "C");

    if (g.getVertexLabel(0) != "A" || g.getVertexLabel(1) != "B" || g.getVertexLabel(2) != "C")
    {
        cout << "Invalid vertex label get/set\n";
        return 1;
    }

    size_t dIdx = g.addVertex("D");
    if (dIdx != 3 || g.vertexCount() != 4 || g.findVertex("D") != 3)
    {
        cout << "Invalid addVertex or findVertex\n";
        return 1;
    }

    Vector<string> labels = g.getVertexLabels();
    if (labels.size() != 4 || labels.get(0) != "A" || labels.get(3) != "D")
    {
        cout << "Invalid getVertexLabels\n";
        return 1;
    }

    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 5);
    g.addEdge(1, 3, 7);
    g.addEdge(2, 3, 12);

    if (!g.hasEdge(0, 1) || g.hasEdge(1, 0))
    {
        cout << "Directed edge check failed\n";
        return 1;
    }

    if (g.getEdgeLabel(0, 1) != 10)
    {
        cout << "Invalid getEdgeLabel\n";
        return 1;
    }

    g.setEdgeLabel(0, 1, 15);
    if (g.getEdgeLabel(0, 1) != 15)
    {
        cout << "Invalid setEdgeLabel\n";
        return 1;
    }

    // проверка NeighborIterator с hasNext/next
    int neighborSum = 0;
    int neighborCount = 0;
    for (MyGraph::NeighborIterator it = g.neighborsBegin(0); it.hasNext(); it.next())
    {
        neighborSum += it.edgeLabel();
        ++neighborCount;
    }
    if (neighborCount != 2 || neighborSum != 20)
    {
        cout << "NeighborIterator hasNext/next failed\n";
        return 1;
    }

    // проверка NeighborIterator с операторами begin/end
    int countOp = 0;
    for (MyGraph::NeighborIterator it = g.neighborsBegin(0); it != g.neighborsEnd(0); ++it)
    {
        if (*it != 1 && *it != 2)
        {
            cout << "NeighborIterator operator* failed\n";
            return 1;
        }
        ++countOp;
    }
    if (countOp != 2)
    {
        cout << "NeighborIterator operator!= failed\n";
        return 1;
    }

    // проверка removeEdge
    g.removeEdge(0, 2);
    if (g.hasEdge(0, 2))
    {
        cout << "removeEdge failed\n";
        return 1;
    }

    // проверка конструктора копирования и присваивания (включая самоприсваивание)
    MyGraph copy(g);
    MyGraph &self = copy;
    copy = self;
    if (copy.vertexCount() != 4 || !copy.hasEdge(0, 1) || copy.getEdgeLabel(0, 1) != 15)
    {
        cout << "Copy/assignment failed\n";
        return 1;
    }

    // проверка removeVertex (удаляем "B" с индексом 1; "C"->1, "D"->2)
    g.removeVertex(1);
    if (g.vertexCount() != 3 || g.getVertexLabel(1) != "C" || g.getVertexLabel(2) != "D")
    {
        cout << "removeVertex failed\n";
        return 1;
    }
    if (g.hasEdge(0, 1))
    {
        cout << "Edge to removed vertex was not erased\n";
        return 1;
    }
    if (!g.hasEdge(1, 2) || g.getEdgeLabel(1, 2) != 12)
    {
        cout << "Remaining edge indices after removeVertex are invalid\n";
        return 1;
    }

    // проверка независимости копии
    if (copy.vertexCount() != 4 || !copy.hasEdge(1, 3))
    {
        cout << "Copy was affected by original mutation\n";
        return 1;
    }

    // проверка конструктора сетки (2x3)
    MyGraph grid(2, 3);
    if (grid.vertexCount() != 6 ||
        !grid.hasEdge(0, 1) || !grid.hasEdge(1, 0) ||
        !grid.hasEdge(0, 3) || !grid.hasEdge(3, 0) ||
        grid.hasEdge(0, 2) || grid.hasEdge(2, 3))
    {
        cout << "Grid constructor failed\n";
        return 1;
    }

    // проверка чтения графа из потока со строковыми метками вершин
    istringstream iss("3\nS M T\n2\nS M 8\nM T 6\n");
    MyGraph fromStream;
    fromStream.read(iss);
    if (iss.fail() ||
        fromStream.vertexCount() != 3 ||
        fromStream.getVertexLabel(0) != "S" ||
        fromStream.getVertexLabel(2) != "T" ||
        !fromStream.hasEdge(0, 1) ||
        fromStream.getEdgeLabel(0, 1) != 8 ||
        !fromStream.hasEdge(1, 2) ||
        fromStream.getEdgeLabel(1, 2) != 6)
    {
        cout << "Graph::read failed\n";
        return 1;
    }

    // проверка некорректного потока (неизвестная вершина в ребре)
    istringstream badIss("2\nA B\n1\nA C 5\n");
    MyGraph badGraph;
    badGraph.read(badIss);
    if (!badIss.fail())
    {
        cout << "Graph::read should fail on unknown vertex\n";
        return 1;
    }

    cout << "Graph tests passed\n";
    return 0;
}
