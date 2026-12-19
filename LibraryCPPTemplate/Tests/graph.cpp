#include <stdexcept>
#include <iostream>
#include <sstream>
#include "graph.h"

bool checkGraph()
{
    try
    {
        Graph<int, int> graph(2);

        if (graph.size() != 4)
            return false;

        for (size_t i = 0; i < graph.size(); ++i)
            graph.set_vertex_data(i, static_cast<int>(i * 10));

        for (size_t i = 0; i < graph.size(); ++i)
        {
            if (graph.get_vertex_data(i) != static_cast<int>(i * 10))
                return false;
        }

        Vector<int> data = graph.get_vertex_data();

        if (data.size() != 4)
            return false;

        for (size_t i = 0; i < data.size(); ++i)
        {
            if (data.get(i) != static_cast<int>(i * 10))
                return false;
        }

        auto it = graph.neighbors(0);

        if (!it.has_next() || it.next() != 3 || it.has_next())
            return false;

        auto centerIt = graph.neighbors(3);

        if (centerIt.next() != 0 || centerIt.next() != 1 ||
            centerIt.next() != 2 || centerIt.has_next())
            return false;

        try
        {
            centerIt.next();
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.get_vertex_data(4);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.set_vertex_data(4, 100);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.neighbors(4);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        std::istringstream input("1 2 3 4");
        graph.read(input);

        for (size_t i = 0; i < graph.size(); ++i)
        {
            if (graph.get_vertex_data(i) != static_cast<int>(i + 1))
                return false;
        }

        std::istringstream invalidInput("1 2");

        try
        {
            graph.read(invalidInput);
            return false;
        }
        catch (const std::runtime_error&)
        {
        }

        Graph<int, int> smallGraph(1);

        if (smallGraph.size() != 1 || smallGraph.neighbors(0).has_next())
            return false;

        smallGraph.set_vertex_data(0, 15);

        try
        {
            Graph<int, int> invalidGraph(0);
            return false;
        }
        catch (const std::invalid_argument&)
        {
        }

        graph.resize(3);

        if (graph.size() != 9 ||
            graph.get_vertex_data(0) != 1 ||
            graph.get_vertex_data(1) != 2 ||
            graph.get_vertex_data(3) != 3 ||
            graph.get_vertex_data(6) != 4)
            return false;

        graph.resize(1);

        if (graph.size() != 1 || graph.get_vertex_data(0) != 1)
            return false;

        graph.resize(2);

        if (graph.size() != 4 || graph.get_vertex_data(0) != 1)
            return false;

        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

int main()
{
    if (!checkGraph())
    {
        std::cout << "Graph checks failed\n";
        return 1;
    }

    Graph<int, int> graph(2);

    for (size_t i = 0; i < graph.size(); ++i)
        graph.set_vertex_data(i, static_cast<int>(i + 1));

    std::cout << "Vertex data: ";

    Vector<int> data = graph.get_vertex_data();

    for (size_t i = 0; i < data.size(); ++i)
        std::cout << data.get(i) << " ";

    std::cout << "\nNeighbors of vertex 0: ";

    auto it = graph.neighbors(0);

    while (it.has_next())
        std::cout << it.next() << " ";

    std::cout << "\nGraph test passed\n";
    return 0;
}
