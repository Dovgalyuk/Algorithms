#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>

#include "graph.h"
#include "vector.h"

using namespace std;

using NamedGraph = Graph<int, string>;

struct Route {
    optional<int64_t> distance;
    size_t next = 0;
};

using Routes = Vector<Vector<Route>>;

struct Path {
    size_t from = 0;
    size_t to = 0;
    int64_t length = 0;
};

Routes InitialRoutes(const NamedGraph& graph) {
    Routes routes(graph.size());
    for (size_t from = 0; from < graph.size(); ++from) {
        Vector<Route>& row = routes.get(from);
        row.resize(graph.size());
        row.set(from, {0, from});
        for (const size_t to : graph.neighbors(from)) {
            const int weight = graph.edge_label(from, to);
            if (from != to || weight < 0) {
                row.set(to, {weight, to});
            }
        }
    }
    return routes;
}

bool Floyd(Routes& routes) {
    for (size_t via = 0; via < routes.size(); ++via) {
        const Vector<Route>& suffixes = routes.get(via);
        if (suffixes.get(via).distance.value() < 0) {
            return false;
        }
        for (size_t from = 0; from < routes.size(); ++from) {
            Vector<Route>& row = routes.get(from);
            const Route& prefix = row.get(via);
            if (!prefix.distance) {
                continue;
            }
            for (size_t to = 0; to < routes.size(); ++to) {
                const Route& suffix = suffixes.get(to);
                if (!suffix.distance) {
                    continue;
                }
                const int64_t length = *prefix.distance + *suffix.distance;
                Route& current = row.get(to);
                if (!current.distance || length < *current.distance) {
                    current = {length, prefix.next};
                }
            }
        }
    }
    return true;
}

optional<Path> LongestShortestPath(const Routes& routes) {
    optional<Path> best;
    for (size_t from = 0; from < routes.size(); ++from) {
        for (size_t to = 0; to < routes.size(); ++to) {
            const auto& length = routes.get(from).get(to).distance;
            if (from != to && length && (!best || *length > best->length)) {
                best = Path{from, to, *length};
            }
        }
    }
    return best;
}

void PrintPath(const NamedGraph& graph, const Routes& routes, const Path& path) {
    cout << path.length << '\n';
    size_t vertex = path.from;
    cout << graph.vertex_label(vertex);
    while (vertex != path.to) {
        vertex = routes.get(vertex).get(path.to).next;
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

    Routes routes = InitialRoutes(graph);
    if (!Floyd(routes)) {
        cout << "NEGATIVE CYCLE\n";
        return EXIT_SUCCESS;
    }

    const auto& best = LongestShortestPath(routes);
    if (best) {
        PrintPath(graph, routes, *best);
    } else {
        cout << "IMPOSSIBLE\n";
    }
    return EXIT_SUCCESS;
}
