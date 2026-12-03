#include <fstream>
#include <iostream>
#include <string>

#include "graph.h"
#include "priority_queue.h"
#include "vector.h"

using namespace std;

typedef Graph<int, int> WeightedGraph;
typedef Vector<string> StringVector;

struct Candidate
{
    string from;
    string to;
    int weight;

    Candidate() : from(), to(), weight(0) {}
    Candidate(const string &f, const string &t, int w) : from(f), to(t), weight(w) {}

    bool operator<(const Candidate &other) const { return weight < other.weight; }
};

typedef Vector<Candidate> CandidateVector;

// Есть ли имя в списке
bool contains(const StringVector &names, const string &name)
{
    for (size_t i = 0; i < names.size(); i++)
        if (names.get(i) == name)
            return true;
    return false;
}

// Кладёт в очередь все рёбра вершины
void add_edges(const WeightedGraph &graph, const string &vertex,
               const StringVector &visited, PriorityQueue<Candidate> &queue)
{
    for (WeightedGraph::NeighborIterator it = graph.neighbors(vertex); it.valid(); it.next())
        if (!contains(visited, it.name()))
            queue.push(Candidate(vertex, it.name(), it.label()));
}

CandidateVector prim(const WeightedGraph &graph, const string &start)
{
    StringVector visited;       
    CandidateVector tree;            // выбранные рёбра
    PriorityQueue<Candidate> queue;    // рёбра, из которых выбираем

    visited.push_back(start);
    add_edges(graph, start, visited, queue);

    while (!queue.empty()) {
        Candidate best = queue.top();
        queue.pop();

        if (contains(visited, best.to))
            continue;                 

        tree.push_back(best);
        visited.push_back(best.to);
        add_edges(graph, best.to, visited, queue);
    }

    return tree;
}

int main(int argc, char *argv[])
{
    try {
        if (argc < 2) {
            cerr << "Usage: Prim <input file>\n";
            return 1;
        }

        ifstream file(argv[1]);
        if (!file) {
            cerr << "Error: cannot open file " << argv[1] << '\n';
            return 1;
        }

        WeightedGraph graph;
        graph.read(file);      

        string start;
        file >> start;           
        if (!file) {
            cerr << "Error: start vertex is missing\n";
            return 1;
        }

        CandidateVector tree = prim(graph, start); //возвращает рёбра

        if (tree.size() + 1 != graph.vertex_count())
        {
            cout << "Graph is not connected: no spanning tree\n";
            return 2;
        }

        int total = 0;
        cout << "Minimum spanning tree edges:\n";
        for (size_t i = 0; i < tree.size(); i++) {
            const Candidate &edge = tree.get(i);
            cout << edge.from << " - " << edge.to << " : " << edge.weight << '\n';
            total += edge.weight;
        }
        cout << "Total weight: " << total << '\n';
    }
    catch (const exception &error)
    {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}