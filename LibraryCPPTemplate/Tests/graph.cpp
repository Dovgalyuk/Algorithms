#include "graph.h"
#include <sstream>
#include <string>
#include <iostream>

void require(bool condition)
{
    if (!condition) throw std::runtime_error("Graph test failed");
}

int main()
{
    try
    {
        typedef Graph<std::string, int> NamedGraph;
        NamedGraph graph(3);
        graph.setVertexLabel(0, "A");
        graph.setVertexLabel(1, "B");
        graph.setVertexLabel(2, "C");
        graph.addEdge(0, 1, 0);
        graph.addEdge(0, 2, -3);
        graph.addEdge(2, 2, 4);
        require(graph.hasEdge(0, 1) && !graph.hasEdge(1, 0));
        require(graph.getEdgeLabel(0, 1) == 0);
        graph.setEdgeLabel(0, 1, 7);
        require(graph.getEdgeLabel(0, 1) == 7);
        size_t expected = 1;
        for (size_t neighbor : graph.neighbors(0)) require(neighbor == expected++);
        require(expected == 3);
        require(graph.neighbors(1).begin() == graph.neighbors(1).end());
        auto it = graph.neighbors(0).begin();
        require(*it++ == 1 && *it == 2);
        NamedGraph copy(graph);
        NamedGraph assigned;
        assigned = graph;
        graph = graph;
        graph.removeEdge(0, 1);
        require(copy.hasEdge(0, 1) && assigned.hasEdge(0, 1));
        graph.removeEdge(0, 1);
        try { graph.getEdgeLabel(0, 1); return 1; }
        catch (const std::out_of_range &) {}
        try { graph.addEdge(10, 0); return 1; }
        catch (const std::out_of_range &) {}
        graph.removeVertex(1);
        require(graph.size() == 2 && graph.getVertexLabel(1) == "C");
        require(graph.hasEdge(0, 1) && graph.getEdgeLabel(0, 1) == -3);
        require(graph.hasEdge(1, 1));
        require(graph.addVertex("D") == 2 && !graph.hasEdge(2, 0));
        Vector<std::string> labels = graph.vertexLabels();
        labels[0] = "Changed";
        require(graph.getVertexLabel(0) == "A");
        graph.resize(5);
        require(graph.hasEdge(0, 1) && !graph.hasEdge(4, 4));
        graph.resize(1);
        graph.removeVertex(0);
        require(graph.size() == 0);
        graph.addVertex("Only");
        std::istringstream good("2 1 X Y X Y 12");
        graph.read(good);
        require(graph.size() == 2 && graph.getEdgeLabel(0, 1) == 12);
        std::istringstream bad("2 1 X X X X 4");
        try { graph.read(bad); return 1; }
        catch (const std::runtime_error &) {}
        require(graph.size() == 2 && graph.getVertexLabel(1) == "Y");
        typedef Graph<int, std::string> OtherGraph;
        OtherGraph other(2);
        other.setVertexLabel(0, 10);
        other.addEdge(0, 1, "road");
        require(other.getEdgeLabel(0, 1) == "road");
        Vector<std::string> values;
        values.resize(2);
        values[0] = "first";
        Vector<std::string> valuesCopy(values);
        values.resize(100);
        values.resize(0);
        values.resize(2);
        require(values[0].empty() && valuesCopy[0] == "first");
        std::cout << "Graph tests passed\n";
    }
    catch (const std::exception &error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
