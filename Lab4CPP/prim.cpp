#include <fstream>
#include <iostream>
#include <string>

#include "graph.h"
#include "priority_queue.h"
#include "vector.h"

using namespace std;

typedef Graph<int, int> WeightedGraph;
typedef Vector<string> StringVector;
typedef Vector<bool> BoolVector;

struct Candidate
{
    size_t from;
    size_t to;
    int weight;

    Candidate() : from(0), to(0), weight(0) {}
    Candidate(size_t f, size_t t, int w) : from(f), to(t), weight(w) {}

    bool operator<(const Candidate &other) const { return weight < other.weight; }
};

typedef Vector<Candidate> TreeEdgeVector;
typedef PriorityQueue<Candidate> CandidateQueue;

// Есть ли имя в списке
size_t find_id(const StringVector &names, const string &name)
{
    for (size_t i = 0; i < names.size(); i++)
        if (names.get(i) == name)
            return i;
    return names.size();
}

void read_graph(WeightedGraph &graph, StringVector &names, istream &input)
{
    long long vertex_num, edge_num;
    input >> vertex_num >> edge_num;
    if (!input || vertex_num < 0 || edge_num < 0)
        throw runtime_error("Input: bad input");

    for (long long i = 0; i < vertex_num; i++)
    {
        string name;
        int label;
        input >> name >> label;
        if (!input)
            throw runtime_error("Input: bad vertex");
        if (find_id(names, name) != names.size())
            throw runtime_error("Input: duplicate vertex " + name);

        names.push_back(name);
        graph.add_vertex(names.size() - 1, label);
    }

    for (long long i = 0; i < edge_num; i++)
    {
        string from_name, to_name;
        int weight;
        input >> from_name >> to_name >> weight;
        if (!input)
            throw runtime_error("Input: bad edge");

        size_t from = find_id(names, from_name);
        size_t to = find_id(names, to_name);
        if (from == names.size())
            throw runtime_error("Input: no such vertex " + from_name);
        if (to == names.size())
            throw runtime_error("Input: no such vertex " + to_name);

        graph.add_edge(from, to, weight);
    }
}

// Кладёт в очередь все рёбра вершины
void add_edges(const WeightedGraph &graph, size_t vertex,
               const BoolVector &visited, CandidateQueue &queue)
{
    for (WeightedGraph::NeighborIterator it = graph.neighbors(vertex); it.valid(); it.next())
        if (!visited.get(it.vertex()))
            queue.push(Candidate(vertex, it.vertex(), it.label()));
}

TreeEdgeVector prim(const WeightedGraph &graph, size_t start)
{
    BoolVector visited; 
    visited.resize(graph.vertex_count());      
    TreeEdgeVector tree;            // выбранные рёбра
    CandidateQueue queue;    // рёбра, из которых выбираем

    visited.set(start, true);
    add_edges(graph, start, visited, queue);

    while (!queue.empty()) {
        Candidate best = queue.top();
        queue.pop();

        if (visited.get(best.to))
            continue;                 

        tree.push_back(best);
        visited.set(best.to, true);
        add_edges(graph, best.to, visited, queue);
    }

    return tree;
}

void write_result(const TreeEdgeVector &tree, const StringVector &names, ostream &output)
{
    int total = 0;
    output << "Minimum spanning tree edges:\n";
    for (size_t i = 0; i < tree.size(); i++)
    {
        const Candidate &edge = tree.get(i);
        output << names.get(edge.from) << " - " << names.get(edge.to) << " : " << edge.weight << '\n';
        total += edge.weight;
    }
    output << "Total weight: " << total << '\n';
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
        StringVector names;
        read_graph(graph, names, file);

        string start_name;
        file >> start_name;
        if (!file)
        {
            cerr << "Error: start vertex is missing\n";
            return 1;
        }

        size_t start = find_id(names, start_name);
        if (start == names.size())
        {
            cerr << "Error: no such vertex " << start_name << '\n';
            return 1;
        }

        TreeEdgeVector tree = prim(graph, start);

        if (tree.size() + 1 != graph.vertex_count())
        {
            cout << "Graph is not connected: no spanning tree\n";
            return 2;
        }

        write_result(tree, names, cout);
    }
    catch (const exception &error)
    {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}