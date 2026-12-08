#include <iostream>
#include <fstream>
#include <vector>
#include "queue.h"

using namespace std;

int bfs(const vector<vector<int>>& graph,
        int start, int finish)
{
    int n = static_cast<int>(graph.size());

    vector<int> dist(n, -1);

    Queue *queue = queue_create();

    dist[start] = 0;
    queue_insert(queue, start);

    while (!queue_empty(queue))
    {
        int current = queue_get(queue);
        queue_remove(queue);

        if (current == finish)
        {
            break;
        }

        for (int i = 0; i < n; i++)
        {
            if (graph[current][i] != 0 &&
                dist[i] == -1)
            {
                dist[i] = dist[current] + 1;
                queue_insert(queue, i);
            }
        }
    }

    int result = dist[finish];

    queue_delete(queue);

    return result;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Input file is not specified\n";
        return 1;
    }

    ifstream fin(argv[1]);

    if (!fin)
    {
        cerr << "Cannot open input file\n";
        return 1;
    }

    int n, start, finish;

    if (!(fin >> n >> start >> finish) ||
        n <= 0 ||
        start < 1 || start > n ||
        finish < 1 || finish > n)
    {
        cerr << "Invalid input data\n";
        return 1;
    }

    vector<vector<int>> graph(n, vector<int>(n));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (!(fin >> graph[i][j]))
            {
                cerr << "Invalid adjacency matrix\n";
                return 1;
            }
        }
    }

    fin.close();

    start--;
    finish--;

    int result = bfs(graph, start, finish);

    ofstream fout;

    if (argc >= 3)
    {
        fout.open(argv[2]);

        if (!fout)
        {
            cerr << "Cannot open output file\n";
            return 1;
        }
    }

    ostream& out = argc >= 3 ? fout : cout;

    if (result == -1)
    {
        out << "IMPOSSIBLE\n";
    }
    else
    {
        out << result << "\n";
    }

    return 0;
}