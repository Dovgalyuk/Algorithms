#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <climits>
#include <limits>
#include <algorithm>
#include "graph.h"

using namespace std;

struct FlowEdge
{
    int capacity = 0;
    int flow = 0;
};

typedef Graph<int, FlowEdge> FlowGraph;
typedef unordered_map<string, size_t> NameToIdMap;
typedef vector<size_t> ParentList;
typedef vector<char> VisitedList;

constexpr size_t INVALID_VERTEX = numeric_limits<size_t>::max();

size_t get_or_add_vertex(FlowGraph &graph, NameToIdMap &name_to_id, const string &name)
{
    auto it = name_to_id.find(name);
    if (it != name_to_id.end())
        return it->second;

    size_t id = graph.add_vertex();
    name_to_id.emplace(name, id);
    return id;
}

int dfs(FlowGraph &graph, size_t u, size_t sink,
        int pushed, ParentList &parent,
        VisitedList &visited)
{
    if (u == sink)
        return pushed;

    visited[u] = 1;

    for (auto it = graph.get_neighbors(u); it.has_next(); ++it)
    {
        size_t v = it.to();
        int residual = it.data().capacity - it.data().flow;

        if (residual > 0 && !visited[v])
        {
            parent[v] = u;
            int result = dfs(graph, v, sink, min(pushed, residual), parent, visited);
            if (result > 0)
                return result;
        }
    }

    return 0;
}

int ford_fulkerson(FlowGraph &graph, size_t source, size_t sink)
{
    if (!graph.has_vertex(source) || !graph.has_vertex(sink) || source == sink)
        return 0;

    size_t n = graph.vertex_count();
    int max_flow = 0;
    ParentList parent(n, INVALID_VERTEX);
    VisitedList visited(n, 0);
    int bottleneck;

    do
    {
        fill(parent.begin(), parent.end(), INVALID_VERTEX);
        fill(visited.begin(), visited.end(), 0);
        bottleneck = dfs(graph, source, sink, INT_MAX, parent, visited);
        max_flow += bottleneck;
        size_t cur = sink;
        while (bottleneck > 0 && cur != source)
        {
            size_t p = parent[cur];
            graph.get_edge_data(p, cur).flow += bottleneck;
            graph.get_edge_data(cur, p).flow -= bottleneck;
            cur = p;
        }
    }
    while (bottleneck > 0);

    return max_flow;
}

int main(int argc, char **argv)
{
    istream *in = &cin;
    ifstream file;
    if (argc > 1)
    {
        file.open(argv[1]);
        if (!file.is_open())
        {
            cerr << "Error opening input file: " << argv[1] << "\n";
            return 1;
        }
        in = &file;
    }

    string source_name, sink_name;
    if (!(*in >> source_name >> sink_name))
    {
        return 1;
    }

    FlowGraph graph;
    NameToIdMap name_to_id;
    size_t source = get_or_add_vertex(graph, name_to_id, source_name);
    size_t sink = get_or_add_vertex(graph, name_to_id, sink_name);

    size_t edge_count = 0;
    if (*in >> edge_count)
    {
        for (size_t i = 0; i < edge_count; ++i)
        {
            string from_name, to_name;
            int cap;
            if (*in >> from_name >> to_name >> cap)
            {
                size_t from = get_or_add_vertex(graph, name_to_id, from_name);
                size_t to = get_or_add_vertex(graph, name_to_id, to_name);
                if (graph.has_edge(from, to))
                {
                    graph.get_edge_data(from, to).capacity += cap;
                }
                else
                {
                    graph.add_edge(from, to, FlowEdge{cap, 0});
                }

                if (!graph.has_edge(to, from))
                {
                    graph.add_edge(to, from, FlowEdge{0, 0});
                }
            }
        }
    }

    cout << "Max flow: " << ford_fulkerson(graph, source, sink) << "\n";

    return 0;
}
