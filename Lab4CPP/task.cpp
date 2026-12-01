#include "task.h"
#include "priorityQueue.h"
#include <ostream>

void add_neighbors(Graph<bool, int>& graph,
                   PriorityQueue<PrimEdge>& queue,
                   const std::string& name) {
    Graph<bool, int>::Iterator it = graph.neighbors(name);

    while (it.has_next()) {
        Graph<bool, int>::Edge edge = it.next();

        if (!graph.get_vertex_value(edge.v_name)) {
            PrimEdge candidate;

            candidate.from = name;
            candidate.to = edge.v_name;
            candidate.weight = edge.value;

            queue.insert(candidate);
        }
    }
}

Vector<PrimEdge> solve(Graph<bool, int>& graph, const std::string& start) {
    PriorityQueue<PrimEdge> queue;
    Vector<PrimEdge> result;

    graph.set_vertex_value(start, true);

    add_neighbors(graph, queue, start);

    while (!queue.empty()) {
        PrimEdge edge = queue.get();

        queue.remove();

        if (!graph.get_vertex_value(edge.to)) {
            graph.set_vertex_value(edge.to, true);

            result.set(result.size(), edge);

            add_neighbors(graph, queue, edge.to);
        }
    }

    return result;
}

void writer(const Vector<PrimEdge>& result, std::ostream& output) {
    for (size_t i = 0; i < result.size(); i++) {
        PrimEdge edge = result.get(i);

        output << edge.from << " " << edge.to << " " << edge.weight << '\n';
    }
}