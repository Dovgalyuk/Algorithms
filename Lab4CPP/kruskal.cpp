#include "kruskal.h"
#include "dsu.h"

struct WeightedEdge {
    MyGraph::id from{};
    MyGraph::id to{};
    int weight{};
};

typedef Vector<WeightedEdge> EdgeVec;

EdgeVec get_edges(MyGraph& graph) {
    EdgeVec edges;

    for (size_t i = 0; i < graph.id_limit(); i++) {
        if (!graph.has_vertex(i)) continue;

        auto iterator = graph.neighbors(i);

        while (iterator.hasNext()) {
            auto neighbor = iterator.next();

            edges.set(edges.size(), WeightedEdge{i, neighbor.to, neighbor.value});
        }
    }

    return edges;
}


void merge(EdgeVec& edges, size_t left, size_t mid, size_t right) {

    EdgeVec temp;

    temp.resize(right - left);

    size_t i = left, j = mid, k = 0;

    while (i < mid && j < right) {
        if (edges.get(i).weight <= edges.get(j).weight) {
            temp.set(k, edges.get(i));
            i++;
        } else {
            temp.set(k, edges.get(j));
            j++;
        }
        k++;
    }

    while (i < mid) {
        temp.set(k, edges.get(i));
        i++;
        k++;
    }

    while (j < right) {
        temp.set(k, edges.get(j));
        j++;
        k++;
    }

    for (size_t n = 0; n < temp.size(); ++n) {
        edges.set(left + n, temp.get(n));
    }

}

void merge_sort(EdgeVec& edges, size_t left, size_t right) {

    if (right - left <= 1) return;

    size_t mid = left + (right - left) / 2;

    merge_sort(edges, left, mid);
    merge_sort(edges, mid, right);

    merge(edges, left, mid, right);
}

bool kruskal(MyGraph& graph, MyGraph& tree) {

    if (graph.size() == 0) return false;

    EdgeVec edges = get_edges(graph);

    merge_sort(edges, 0, edges.size());

    DSU dsu(graph.id_limit());

    MyGraph res(graph.id_limit());

    size_t count = 0;

    for (size_t i = 0; i < graph.id_limit(); ++i) {
        if (graph.has_vertex(i)) {
            res.set_vertex_value(i, graph.get_vertex_value(i));
        } else {
            res.remove_vertex(i);
        }
    }


    for (size_t i = 0; i < edges.size(); ++i) {
        WeightedEdge e = edges.get(i);

        if (dsu.unite(e.from, e.to)) {
            if (!res.add_edge(e.from, e.to, e.weight)) return false;
            count++;
        }

        if (count == graph.size() - 1) break;
    }

    if (count != graph.size() - 1) return false;

    tree = res;
    return true;
}