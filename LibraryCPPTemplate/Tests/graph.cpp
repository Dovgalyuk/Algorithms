#include <stdexcept>
#include <iostream>
#include <sstream>
#include "graph.h"

bool checkGraph()
{
    try
    {
        Graph<int, int> graph(2, 2);

        if (graph.size() != 8)
            return false;

        for (size_t i = 0; i < graph.size(); ++i)
            graph.set_vertex_data(i, static_cast<int>(i * 10));

        for (size_t i = 0; i < graph.size(); ++i)
        {
            if (graph.get_vertex_data(i) != static_cast<int>(i * 10))
                return false;
        }

        Vector<int> data = graph.get_vertex_data();

        if (data.size() != 8)
            return false;

        for (size_t i = 0; i < data.size(); ++i)
        {
            if (data.get(i) != static_cast<int>(i * 10))
                return false;
        }

        auto it = graph.neighbors(0);

        if (it.next() != 1 || it.next() != 3 || it.has_next())
            return false;

        try
        {
            it.next();
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.get_vertex_data(8);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.set_vertex_data(8, 100);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        try
        {
            graph.neighbors(8);
            return false;
        }
        catch (const std::out_of_range&)
        {
        }

        std::istringstream input("1 2 3 4 5 6 7 8");
        graph.read(input);

        for (size_t i = 0; i < graph.size(); ++i)
        {
            if (graph.get_vertex_data(i) != static_cast<int>(i + 1))
                return false;
        }

        std::istringstream invalidInput("1 2 3");

        try
        {
            graph.read(invalidInput);
            return false;
        }
        catch (const std::runtime_error&)
        {
        }

        Graph<int, int> smallGraph(1, 1);

        if (smallGraph.size() != 2)
            return false;

        smallGraph.set_vertex_data(0, 15);
        smallGraph.set_vertex_data(1, 25);

        auto smallIt = smallGraph.neighbors(0);

        if (!smallIt.has_next() || smallIt.next() != 1)
            return false;

        if (smallIt.has_next())
            return false;

        try
        {
            Graph<int, int> invalidGraph(0, 2);
            return false;
        }
        catch (const std::invalid_argument&)
        {
        }

        graph.resize(3, 2);

        if (graph.size() != 12)
            return false;

        if (graph.get_vertex_data(0) != 1 ||
            graph.get_vertex_data(7) != 8)
            return false;

        graph.resize(1, 2);

        if (graph.size() != 4)
            return false;

        if (graph.get_vertex_data(0) != 1 ||
            graph.get_vertex_data(3) != 4)
            return false;

        graph.resize(2, 2);

        if (graph.size() != 8)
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

    Graph<int, int> graph(2, 2);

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