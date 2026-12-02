#include "helper.h"

size_t find_index(Names& names, const std::string& name) {
    for (size_t i = 0; i < names.size(); ++i) {
        if (names.get(i) == name) return i;
    }

    return names.size();
}


// void writer(MyGraph& tree, std::ofstream& out) {
//     Vector<std::string> names = tree.get_vertex_names();
//     long total = 0;
//
//     for (size_t i = 0; i < names.size(); i++) {
//         auto iterator =  tree.neighbors(names.get(i));
//
//         while (iterator.hasNext()) {
//             auto neighbor = iterator.next();
//
//             out << names.get(i) << " " << neighbor.to << " " << neighbor.value << "\n";
//
//             total += neighbor.value;
//         }
//     }
//
//     out << total << "\n";
// }
