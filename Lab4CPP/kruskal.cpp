#include "kruskal.h"
#include "dsu.h"

struct WeightedEdge {
    size_t from{};
    size_t to{};
    int weight{};
};

size_t find_index(Vector<std::string>& names, const std::string& name) {
    for (size_t i = 0; i < names.size(); ++i) {
        if (names.get(i) == name) return i;
    }
    return names.size();
}

Vector<WeightedEdge> get_edges(MyGraph& graph, Vector<std::string>& names) {
    Vector<WeightedEdge> edges;

    for (size_t i = 0; i < names.size(); ++i) {
        auto iterator = graph.neighbors(names.get(i));

        while (iterator.hasNext()) {
            auto neighbor = iterator.next();

            const size_t to = find_index(names, neighbor.to);

            if (to == names.size()) continue;

            edges.set(edges.size(), WeightedEdge{i, to, neighbor.value});
        }
    }

    return edges;
}


void merge(Vector<WeightedEdge>& edges, size_t left, size_t mid, size_t right) {

    Vector<WeightedEdge> temp;

    size_t i = left, j = mid;

    while (i < mid && j < right) {
        if (edges.get(i).weight <= edges.get(j).weight) {
            temp.set(temp.size(), edges.get(i));
            i++;
        } else {
            temp.set(temp.size(), edges.get(j));
            j++;
        }
    }

    while (i < mid) {
        temp.set(temp.size(), edges.get(i));
        i++;
    }

    while (j < right) {
        temp.set(temp.size(), edges.get(j));
        j++;
    }

    for (size_t n = 0; n < temp.size(); ++n) {
        edges.set(left + n, temp.get(n));
    }

}

void merge_sort(Vector<WeightedEdge>& edges, size_t left, size_t right) {

    if (right - left <= 1) return;

    size_t mid = left + (right - left) / 2;

    merge_sort(edges, left, mid);
    merge_sort(edges, mid, right);

    merge(edges, left, mid, right);
}
