#include <iostream>
#include <fstream>
#include "../LibraryCPPTemplate/graph.h"
#include "../LibraryCPPTemplate/GraphIterator.h"
#include "../LibraryCPPTemplate/FloydAlgoritm.h"

using namespace std;

int main(int argc, char** argv) {
    Graph<string, double> g;

    try {
        if (argc > 1) {
            ifstream fin(argv[1]);
            if (!fin) { cerr << "Не удалось открыть файл: " << argv[1] << "\n"; return 1; }
            g.readFrom(fin);
        } else {
            g.readFrom(cin);
        }
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    cout << "Граф загружен\n";
    cout << "Количество вершин: " << g.vertexCount() << "\n";

    const auto& names = g.vertexNames();
    for (size_t i = 0; i < names.size(); ++i) {
        const string& name = names.get(i);
        cout << "  Вершина " << name
             << " (пометка = " << g.getVertexLabel(name) << ")\n";
        for (auto it = beginNeighbors(g, name); it != endNeighbors(g, name); ++it)
            cout << "     ребро -> " << it->to
                 << " (вес = " << it->label << ")\n";
    }

    cout << "\nАлгоритм Флойда: самый длинный из кратчайших путей ===\n";

    auto res = findLongestShortestPath(g);
    if (!res.found) {
        cout << "Достижимых пар вершин не найдено.\n";
        return 0;
    }

    cout << "Максимальное кратчайшее расстояние = " << res.maxShortestDistance << "\n";
    cout << "Путь: ";
    for (size_t i = 0; i < res.path.size(); ++i) {
        if (i) cout << " -> ";
        cout << res.path[i];
    }
    cout << "\n";

    return 0;
}