#include <iostream>
#include <climits>
#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>

#include "graph.h"

using namespace std;

int ford_fulkerson(vector<vector<int>> &residual,
                   size_t source,
                   size_t sink)
{
    size_t n = residual.size();
    int max_flow = 0;

    while (true)
    {
        vector<int> parent(n, -1);
        vector<size_t> queue;

        queue.push_back(source);
        parent[source] = (int)source;

        size_t head = 0;

        while (head < queue.size())
        {
            size_t current = queue[head];
            head++;

            for (size_t next = 0; next < n; next++)
            {
                if (residual[current][next] > 0 &&
                    parent[next] == -1)
                {
                    parent[next] = (int)current;
                    queue.push_back(next);
                }
            }
        }

        if (parent[sink] == -1)
            break;

        int flow = INT_MAX;
        size_t current = sink;

        while (current != source)
        {
            size_t previous = (size_t)parent[current];

            if (residual[previous][current] < flow)
                flow = residual[previous][current];

            current = previous;
        }

        current = sink;

        while (current != source)
        {
            size_t previous = (size_t)parent[current];

            residual[previous][current] -= flow;
            residual[current][previous] += flow;

            current = previous;
        }

        max_flow += flow;
    }

    return max_flow;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
        throw invalid_argument("no input file");

    ifstream input(argv[1]);

    if (!input)
        throw runtime_error("cant open input file");

    istream &in = input;
    size_t vertex_count;
    size_t edge_count;

    in >> vertex_count >> edge_count;

    vector<string> names(vertex_count);

    for (size_t i = 0; i < vertex_count; i++)
        in >> names[i];

    Graph<int, int> graph(vertex_count);

    for (size_t i = 0; i < edge_count; i++)
    {
        string from_name;
        string to_name;
        int capacity;

        in >> from_name >> to_name >> capacity;
        if (capacity <= 0)
            throw invalid_argument("сapacity must be positive");

        size_t from = vertex_count;
        size_t to = vertex_count;

        for (size_t j = 0; j < vertex_count; j++)
        {
            if (names[j] == from_name)
                from = j;

            if (names[j] == to_name)
                to = j;
        }

        if (from == vertex_count || to == vertex_count)
            throw invalid_argument("unknown vertex name");

        graph.add_edge(from, to, capacity);
    }

    string source_name;
    string sink_name;

    in >> source_name >> sink_name;
    size_t source = vertex_count;
    size_t sink = vertex_count;

    for (size_t i = 0; i < vertex_count; i++)
    {
        if (names[i] == source_name)
            source = i;

        if (names[i] == sink_name)
            sink = i;
    }

    if (source == vertex_count || sink == vertex_count)
        throw invalid_argument("unknown sorce or sink");

    if (source == sink)
        throw invalid_argument("source and sink must be different");
    vector<vector<int>> residual(
        vertex_count,
        vector<int>(vertex_count, 0));

    for (size_t i = 0; i < vertex_count; i++)
    {
        Graph<int, int>::NeighborIterator iterator =
            graph.neighbors(i);

        while (iterator.has_next())
        {
            size_t j = iterator.next();
            residual[i][j] = graph.get_edge_mark(i, j);
        }
    }
    int result = ford_fulkerson(residual, source, sink);

    cout << result << "\n";

    for (size_t i = 0; i < vertex_count; i++)
    {
        Graph<int, int>::NeighborIterator iterator =
            graph.neighbors(i);

        while (iterator.has_next())
        {
            size_t j = iterator.next();

            cout << names[i] << " -> " << names[j]
                 << ": " << graph.get_edge_mark(i, j) << "\n";
        }
    }
    return 0;
}