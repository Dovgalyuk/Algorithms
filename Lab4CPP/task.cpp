#include <string>
#include "task.h"
#include "priorityQueue.h"
#include <ostream>

int find_id(const VectorString& names, const std::string& name) {
    for (size_t i = 0; i < names.size(); i++) {
        if (names.get(i) == name) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

void add_neighbors(GraphPrim& graph,
                   PriorityQueue<PrimEdge>& queue,
                   const size_t id) {
    GraphPrim::Iterator it = graph.neighbors(id);

    while (it.has_next()) {
        GraphPrim::Edge edge = it.next();

        if (!graph.get_vertex_value(edge.id)) {
            PrimEdge candidate{};

            candidate.from = id;
            candidate.to = edge.id;
            candidate.weight = edge.value;

            queue.insert(candidate);
        }
    }
}

VectorPrim solve(GraphPrim& graph, const size_t start) {
    PriorityQueue<PrimEdge> queue;
    VectorPrim result;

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

void reader(GraphPrim& graph, VectorString& names, std::istream& input) {
    size_t v_count;
    size_t e_count;

    input >> v_count >> e_count;

    for (size_t i = 0; i < v_count; i++) {
        std::string name;
        bool value;

        input >> name >> value;

        names.set(i, name);
        graph.add_vertex(i, value);
    }

    for (size_t i = 0; i < e_count; i++) {
        std::string first;
        std::string second;
        int weight;

        input >> first >> second >> weight;

        int from = find_id(names, first);
        int to = find_id(names, second);

        if (from != -1 && to != -1) {
            graph.add_edge(from, to, weight);
            graph.add_edge(to, from, weight);
        }
    }
}

void writer(const VectorPrim& result, const VectorString& names, std::ostream& output) {
    for (size_t i = 0; i < result.size(); i++) {
        PrimEdge edge = result.get(i);

        output << names.get(edge.from) << " " << names.get(edge.to) << " " << edge.weight << '\n';
    }
}