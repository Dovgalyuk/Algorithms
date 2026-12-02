#include "helper.h"

void writer(MyGraph& tree, Names& names, std::ofstream& out) {
    long total = 0;

    for (size_t i = 0; i < tree.id_limit(); i++) {
        if (!tree.has_vertex(i)) continue;

        auto iterator = tree.neighbors(i);

        while (iterator.hasNext()) {
            auto neighbor = iterator.next();

            out << names.get(i) << " " << names.get(neighbor.to) << " " << neighbor.value << "\n";

            total += neighbor.value;
        }
    }

    out << total << "\n";
}
