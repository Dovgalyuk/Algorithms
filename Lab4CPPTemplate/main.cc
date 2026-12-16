#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <istream>
#include <optional>
#include <string>

#include "graph.h"

using namespace std;

struct Route {
    int64_t length = 0;
    size_t next = 0;
};

istream& operator>>(istream& input, Route& route) {
    int weight = 0;
    if (input >> weight) {
        route.length = weight;
    }
    return input;
}

using NamedGraph = Graph<Route, string>;

struct Path {
    size_t from = 0;
    size_t to = 0;
    int64_t length = 0;
};

void InitRoutes(NamedGraph& graph) {
    for (size_t from = 0; from < graph.size(); ++from) {
        if (!graph.HasEdge(from, from) || graph.edge_label(from, from).length > 0) {
            graph.AddEdge(from, from, {0, from});
        }
        for (const size_t to : graph.neighbors(from)) {
            const int64_t weight = graph.edge_label(from, to).length;
            graph.set_edge_label(from, to, {weight, to});
        }
    }
}

bool Floyd(NamedGraph& graph) {
    InitRoutes(graph);
    for (size_t via = 0; via < graph.size(); ++via) {
        if (graph.edge_label(via, via).length < 0) {
            return false;
        }
        for (size_t from = 0; from < graph.size(); ++from) {
            if (from == via || !graph.HasEdge(from, via)) {
                continue;
            }
            const Route& prefix = graph.edge_label(from, via);
            for (const size_t to : graph.neighbors(via)) {
                const int64_t length = prefix.length + graph.edge_label(via, to).length;
                if (!graph.HasEdge(from, to) || length < graph.edge_label(from, to).length) {
                    graph.AddEdge(from, to, {length, prefix.next});
                }
            }
        }
    }
    return true;
}

optional<Path> LongestShortestPath(const NamedGraph& graph) {
    optional<Path> best;
    for (size_t from = 0; from < graph.size(); ++from) {
        for (const size_t to : graph.neighbors(from)) {
            const int64_t length = graph.edge_label(from, to).length;
            if (from != to && (!best || length > best->length)) {
                best = Path{from, to, length};
            }
        }
    }
    return best;
}

void PrintPath(const NamedGraph& graph, const Path& path) {
    cout << path.length << '\n';
    size_t vertex = path.from;
    cout << graph.vertex_label(vertex);
    while (vertex != path.to) {
        vertex = graph.edge_label(vertex, path.to).next;
        cout << " -> " << graph.vertex_label(vertex);
    }
    cout << '\n';
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <input_file>\n";
        return EXIT_FAILURE;
    }

    ifstream input(argv[1]);
    if (!input) {
        cerr << "Unable to open input file: " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    NamedGraph graph;
    if (!(input >> graph) || !(input >> ws).eof()) {
        cerr << "Invalid graph\n";
        return EXIT_FAILURE;
    }

    if (!Floyd(graph)) {
        cout << "NEGATIVE CYCLE\n";
        return EXIT_SUCCESS;
    }

    const auto& best = LongestShortestPath(graph);
    if (best) {
        PrintPath(graph, *best);
    } else {
        cout << "IMPOSSIBLE\n";
    }
    return EXIT_SUCCESS;
}
