#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <stdexcept>
#include <utility>
#include "Graph.h"
#include "PriorityQueue.h"

template <typename VertexMark, typename EdgeMark>
struct DijkstraResult
{
    bool reachable;
    EdgeMark distance;
    Vector<std::string> path;
};

template <typename VertexMark, typename EdgeMark>
DijkstraResult<VertexMark, EdgeMark> dijkstra(
    const Graph<VertexMark, EdgeMark>& graph,
    size_t start,
    size_t end)
{
    DijkstraResult<VertexMark, EdgeMark> result;
    result.reachable = false;

    size_t n = graph.vertexCount();

    if (start == end)
    {
        result.reachable = true;
        result.distance = EdgeMark();
        result.path.resize(1);
        result.path.set(0, graph.getVertexName(start));
        return result;
    }

    Vector<EdgeMark> dist;
    dist.resize(n);
    for (size_t i = 0; i < n; ++i) dist.set(i, std::numeric_limits<EdgeMark>::max());

    Vector<size_t> prev;
    prev.resize(n);
    for (size_t i = 0; i < n; ++i) prev.set(i, n);

    dist.set(start, EdgeMark());

    PriorityQueue<std::pair<EdgeMark, size_t>> pq;
    pq.push(std::make_pair(EdgeMark(), start));

    while (!pq.empty())
    {
        std::pair<EdgeMark, size_t> current = pq.top();
        pq.pop();

        EdgeMark d = current.first;
        size_t u = current.second;

        if (d > dist.get(u)) continue;

        for (auto it = graph.neighborsBegin(u); it != graph.neighborsEnd(u); ++it)
        {
            size_t v = *it;
            EdgeMark weight = graph.getEdgeMark(u, v);
            EdgeMark newDist = d + weight;

            if (newDist < dist.get(v))
            {
                dist.set(v, newDist);
                prev.set(v, u);
                pq.push(std::make_pair(newDist, v));
            }
        }
    }

    if (dist.get(end) == std::numeric_limits<EdgeMark>::max()) return result;

    result.reachable = true;
    result.distance = dist.get(end);

    Vector<std::string> path;
    size_t current = end;
    while (current != start)
    {
        path.resize(path.size() + 1);
        path.set(path.size() - 1, graph.getVertexName(current));
        current = prev.get(current);
    }
    path.resize(path.size() + 1);
    path.set(path.size() - 1, graph.getVertexName(start));

    result.path.resize(path.size());
    for (size_t i = 0; i < path.size(); ++i)
        result.path.set(i, path.get(path.size() - 1 - i));

    return result;
}

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input.is_open())
    {
        std::cerr << "Cannot open file: " << argv[1] << "\n";
        return 1;
    }

    typedef Graph<std::string, int> MyGraph;

    MyGraph graph;
    input >> graph;

    std::string startName, endName;
    input >> startName >> endName;

    try
    {
        size_t start = graph.findVertex(startName);
        size_t end = graph.findVertex(endName);

        DijkstraResult<std::string, int> result = dijkstra(graph, start, end);

        if (result.reachable)
        {
            for (size_t i = 0; i < result.path.size(); ++i)
            {
                if (i > 0) std::cout << " ";
                std::cout << result.path.get(i);
            }
            std::cout << std::endl;
        }
        else
        {
            std::cout << "IMPOSSIBLE" << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}