#include "graph.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

int fail(const char* message)
{
    std::cerr << message << '\n';
    return 1;
}

int main()
{
    Graph<int, std::string> graph(3);

    if(graph.vertexCount() != 3)
        return fail("Invalid initial vertex count");

    graph.setVertexLabel(0, "A");
    graph.setVertexLabel(1, "B");
    graph.setVertexLabel(2, "C");

    if(graph.getVertexLabel(0) != "A" ||
        graph.getVertexLabel(1) != "B" ||
        graph.getVertexLabel(2) != "C")
    {
        return fail("Invalid vertex labels");
    }

    Vector<std::string> labels = graph.getVertexLabels();

    if(labels.size() != 3 ||
        labels.get(0) != "A" ||
        labels.get(1) != "B" ||
        labels.get(2) != "C")
    {
        return fail("Invalid vertex labels vector");
    }



    graph.addEdge(0, 1, 5);
    graph.addEdge(0, 2, 2);
    graph.addEdge(2, 1, 1);

    if(!graph.hasEdge(0, 1))
        return fail("Edge A -> B was not added");

    if(graph.hasEdge(1, 0))
        return fail("Unexpected reverse edge B -> A");

    if(graph.getEdgeLabel(0, 1) != 5)
        return fail("Invalid edge label");




    graph.setEdgeLabel(0, 1, 7);

    if(graph.getEdgeLabel(0, 1) != 7)
        return fail("Edge label was not changed");




    Graph<int, std::string>::NeighborIterator iterator =
        graph.neighborsBegin(0);

    Graph<int, std::string>::NeighborIterator end =
        graph.neighborsEnd(0);

    if(iterator == end || *iterator != 1)
        return fail("Invalid first neighbor of A");

    ++iterator;

    if(iterator == end || *iterator != 2)
        return fail("Invalid second neighbor of A");

    ++iterator;

    if(iterator != end)
        return fail("Too many neighbors of A");




    graph.removeEdge(0, 1);

    if(graph.hasEdge(0, 1))
        return fail("Edge A -> B was not removed");

    bool missingEdgeException = false;

    try
    {
        graph.getEdgeLabel(0, 1);
    }
    catch (const std::logic_error&)
    {
        missingEdgeException = true;
    }

    if(!missingEdgeException)
        return fail("Missing edge label must produce an exception");




    size_t newVertex = graph.addVertex("D");

    if(newVertex != 3 || graph.vertexCount() != 4)
        return fail("Invalid added vertex");

    if(graph.getVertexLabel(3) != "D")
        return fail("Invalid added vertex label");




    if(!graph.hasEdge(0, 2) ||
        graph.getEdgeLabel(0, 2) != 2 ||
        !graph.hasEdge(2, 1))
    {
        return fail("Edges were damaged after adding a vertex");
    }

    graph.addEdge(3, 0, 9);




    graph.removeVertex(1);

    if(graph.vertexCount() != 3)
        return fail("Invalid vertex count after removal");





    if(graph.getVertexLabel(0) != "A" ||
        graph.getVertexLabel(1) != "C" ||
        graph.getVertexLabel(2) != "D")
    {
        return fail("Invalid labels after removing a vertex");
    }




    if(!graph.hasEdge(0, 1) ||
        graph.getEdgeLabel(0, 1) != 2)
    {
        return fail("Edge A -> C was damaged after vertex removal");
    }




    if(!graph.hasEdge(2, 0) ||
        graph.getEdgeLabel(2, 0) != 9)
    {
        return fail("Edge D -> A was damaged after vertex removal");
    }




    size_t vertex = 0;

    if(!graph.findVertex("C", vertex) || vertex != 1)
        return fail("Cannot find vertex C");

    if(graph.findVertex("Unknown", vertex))
        return fail("Found a vertex that does not exist");



    Graph<int, std::string> graphCopy = graph;
    graph.setVertexLabel(0, "Changed");

    if(graphCopy.getVertexLabel(0) != "A")
        return fail("Graph copy is not independent");




    std::istringstream input(
        "4 4\n"
        "A B C D\n"
        "A B 4\n"
        "A C 1\n"
        "C B 2\n"
        "B D 3\n"
    );

    Graph<int, std::string> parsedGraph(0);
    input >> parsedGraph;

    if(!input)
        return fail("Cannot read graph from stream");

    if(parsedGraph.vertexCount() != 4)
        return fail("Invalid parsed vertex count");

    size_t a = 0;
    size_t b = 0;
    size_t c = 0;
    size_t d = 0;

    if(!parsedGraph.findVertex("A", a) ||
        !parsedGraph.findVertex("B", b) ||
        !parsedGraph.findVertex("C", c) ||
        !parsedGraph.findVertex("D", d))
    {
        return fail("Cannot find parsed vertices");
    }

    if(!parsedGraph.hasEdge(a, b) ||
        parsedGraph.getEdgeLabel(a, b) != 4 ||
        !parsedGraph.hasEdge(a, c) ||
        parsedGraph.getEdgeLabel(a, c) != 1 ||
        !parsedGraph.hasEdge(c, b) ||
        parsedGraph.getEdgeLabel(c, b) != 2 ||
        !parsedGraph.hasEdge(b, d) ||
        parsedGraph.getEdgeLabel(b, d) != 3)
    {
        return fail("Invalid parsed edges");
    }

    std::cout << "Graph template tests passed\n";
    return 0;
}
