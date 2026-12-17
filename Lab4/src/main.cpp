#include "ford_fulkerson.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: Lab4 <input_file>\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input)
    {
        std::cerr << "Cannot open input file: " << argv[1] << '\n';
        return 1;
    }

    try
    {
        Graph<long long, std::string> graph;
        graph.read(input);

        std::string source;
        std::string sink;
        if (!(input >> source >> sink))
            throw std::runtime_error("Source and sink names are missing");

        const size_t source_index = graph.get_vertex_index(source);
        const size_t sink_index = graph.get_vertex_index(sink);

        FordFulkerson algorithm(graph);
        std::cout << "Maximum flow: "
                  << algorithm.find_max_flow(source_index, sink_index) << '\n';
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
