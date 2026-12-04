#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>

#include "graph.h"
#include "vector.h"
using namespace std;

typedef Graph<string, int> MyGraph;
typedef Vector<size_t> IndexVector;
typedef Vector<int> VisitedVector;

bool findAugmentingPath(const MyGraph &residual, size_t source, size_t sink, IndexVector &parent, int &pathFlow)
{
    size_t n = residual.vertexCount();
    VisitedVector visited;
    visited.resize(n);

    for (size_t i = 0; i < n; ++i)
    {
        visited.set(i, 0);
        parent.set(i, MyGraph::npos);
    }

    IndexVector queue;
    queue.resize(1);
    queue.set(0, source);
    visited.set(source, 1);

    size_t head = 0;
    bool found = false;
    while (head < queue.size() && !found)
    {
        size_t u = queue.get(head++);
        for (MyGraph::NeighborIterator it = residual.neighborsBegin(u); it.hasNext(); it.next())
        {
            size_t v = it.vertex();
            int cap = it.edgeLabel();
            if (!visited.get(v) && cap > 0)
            {
                visited.set(v, 1);
                parent.set(v, u);
                if (v == sink)
                {
                    found = true;
                    break;
                }
                size_t pos = queue.size();
                queue.resize(pos + 1);
                queue.set(pos, v);
            }
        }
    }

    if (!found)
    {
        return false;
    }

    pathFlow = numeric_limits<int>::max();
    for (size_t v = sink; v != source; v = parent.get(v))
    {
        size_t u = parent.get(v);
        int cap = residual.getEdgeLabel(u, v);
        pathFlow = min(pathFlow, cap);
    }
    return true;
}

int fordFulkerson(const MyGraph &graph, size_t source, size_t sink)
{
    if (source == sink)
    {
        return 0;
    }

    MyGraph residual(graph);
    size_t n = residual.vertexCount();
    for (size_t u = 0; u < n; ++u)
    {
        for (MyGraph::NeighborIterator it = graph.neighborsBegin(u); it.hasNext(); it.next())
        {
            size_t v = it.vertex();
            if (!residual.hasEdge(v, u))
            {
                residual.addEdge(v, u, 0);
            }
        }
    }

    IndexVector parent;
    parent.resize(n);
    int maxFlow = 0;
    int pathFlow = 0;

    while (findAugmentingPath(residual, source, sink, parent, pathFlow))
    {
        for (size_t v = sink; v != source; v = parent.get(v))
        {
            size_t u = parent.get(v);
            residual.setEdgeLabel(u, v, residual.getEdgeLabel(u, v) - pathFlow);
            residual.setEdgeLabel(v, u, residual.getEdgeLabel(v, u) + pathFlow);
        }
        maxFlow += pathFlow;
    }

    return maxFlow;
}

int main(int argc, char **argv)
{
    ifstream fileInput;
    istream *in = &cin;
    if (argc >= 2)
    {
        fileInput.open(argv[1]);
        if (!fileInput.is_open())
        {
            cerr << "Cannot open " << argv[1] << "\n";
            return 1;
        }
        in = &fileInput;
    }

    MyGraph graph;
    graph.read(*in);
    string sourceName;
    string sinkName;
    if (in->fail() || !(*in >> sourceName >> sinkName))
    {
        cerr << "Invalid input format\n";
        return 1;
    }

    size_t source = graph.findVertex(sourceName);
    size_t sink = graph.findVertex(sinkName);
    if (source == MyGraph::npos || sink == MyGraph::npos)
    {
        cerr << "Source or sink vertex not found\n";
        return 1;
    }

    int maxFlow = fordFulkerson(graph, source, sink);
    cout << maxFlow << "\n";
    return 0;
}
