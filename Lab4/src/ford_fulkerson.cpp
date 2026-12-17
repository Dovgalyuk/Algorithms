#include "ford_fulkerson.h"

#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>

FordFulkerson::FordFulkerson(const Graph<long long, std::string> &graph)
    : graph_(graph), residual_capacity_()
{
}

bool FordFulkerson::bfs(size_t source, size_t sink, Vector<long long> &parent) const
{
    const size_t vertex_count = graph_.size();
    parent.resize(vertex_count);

    for (size_t i = 0; i < vertex_count; ++i)
        parent.set(i, -1);

    std::queue<size_t> queue;
    parent.set(source, static_cast<long long>(source));
    queue.push(source);

    while (!queue.empty())
    {
        const size_t current = queue.front();
        queue.pop();

        for (size_t next = 0; next < vertex_count; ++next)
        {
            if (residual_capacity_.get(current).get(next) <= 0 || parent.get(next) != -1)
                continue;

            parent.set(next, static_cast<long long>(current));
            if (next == sink)
                return true;
            queue.push(next);
        }
    }

    return false;
}

long long FordFulkerson::find_max_flow(size_t source_index, size_t sink_index)
{
    const size_t vertex_count = graph_.size();
    if (source_index >= vertex_count || sink_index >= vertex_count)
        throw std::out_of_range("Source or sink index is out of range");

    if (source_index == sink_index)
        throw std::invalid_argument("Source and sink must be different vertices");

    residual_capacity_.resize(vertex_count);
    for (size_t i = 0; i < vertex_count; ++i)
    {
        Vector<long long> row;
        row.resize(vertex_count);
        for (size_t j = 0; j < vertex_count; ++j)
        {
            long long capacity = 0;
            if (graph_.has_edge(i, j))
            {
                capacity = graph_.get_edge_mark(i, j);
                if (capacity < 0)
                    throw std::invalid_argument("Edge capacity cannot be negative");
            }
            row.set(j, capacity);
        }
        residual_capacity_.set(i, std::move(row));
    }

    long long max_flow = 0;
    Vector<long long> parent;

    while (bfs(source_index, sink_index, parent))
    {
        long long path_flow = std::numeric_limits<long long>::max();

        for (size_t vertex = sink_index; vertex != source_index;
             vertex = static_cast<size_t>(parent.get(vertex)))
        {
            const size_t previous = static_cast<size_t>(parent.get(vertex));
            const long long residual = residual_capacity_.get(previous).get(vertex);
            if (residual < path_flow)
                path_flow = residual;
        }

        for (size_t vertex = sink_index; vertex != source_index;
             vertex = static_cast<size_t>(parent.get(vertex)))
        {
            const size_t previous = static_cast<size_t>(parent.get(vertex));
            Vector<long long> forward_row = residual_capacity_.get(previous);
            Vector<long long> backward_row = residual_capacity_.get(vertex);

            forward_row.set(vertex, forward_row.get(vertex) - path_flow);
            if (backward_row.get(previous) > std::numeric_limits<long long>::max() - path_flow)
                throw std::overflow_error("Residual capacity overflow");
            backward_row.set(previous, backward_row.get(previous) + path_flow);

            residual_capacity_.set(previous, std::move(forward_row));
            residual_capacity_.set(vertex, std::move(backward_row));
        }

        if (max_flow > std::numeric_limits<long long>::max() - path_flow)
            throw std::overflow_error("Maximum flow overflow");
        max_flow += path_flow;
    }

    return max_flow;
}
