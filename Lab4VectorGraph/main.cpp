#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <utility>
#include <vector>

#include "graph.h"

using namespace std;

int main(int argc, char* argv[]){
    if(argc != 2){
        cout << "usage: graph_dijkstra <input_file>\n";
        return 1;
    }

    ifstream input(argv[1]);

    if(!input){
        cout << "cannot open file\n";
        return 1;
    }

    Graph<int, string> graph(0);

    if(!(input >> graph)){
        cout << "invalid graph\n";
        return 1;
    }

    string startName;
    string finishName;

    if(!(input >> startName >> finishName)){
        cout << "start/finish not found\n";
        return 1;
    }

    size_t start = 0;
    size_t finish = 0;

    if(!graph.findVertex(startName, start) || !graph.findVertex(finishName, finish)){
        cout << "start/finish not found\n";
        return 1;
    }

    const long long infinity = numeric_limits<long long>::max();
    const size_t count = graph.vertexCount();

    for(size_t vertex = 0; vertex < count; vertex++){
        Graph<int, string>::NeighborIterator end = graph.neighborsEnd(vertex);

        for(Graph<int, string>::NeighborIterator iterator = graph.neighborsBegin(vertex);
            iterator != end; iterator++){
            if(graph.getEdgeLabel(vertex, *iterator) < 0){
                cout << "negative edge weight\n";
                return 1;
            }
        }
    }

    Vector<long long> distance;
    Vector<size_t> parent;
    Vector<bool> processed;

    distance.resize(count);
    parent.resize(count);
    processed.resize(count);

    for(size_t i = 0; i < count; i++){
        distance.set(i, infinity);
        parent.set(i, count);
        processed.set(i, false);
    }

    distance.set(start, 0);

    typedef pair<long long, size_t> QueueItem;
    priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> queue;
    queue.push(QueueItem(0, start));

    while(!queue.empty()){
        QueueItem item = queue.top();
        queue.pop();

        long long currentDistance = item.first;
        size_t current = item.second;

        if(processed.get(current)){
            continue;
        }

        processed.set(current, true);

        if(current == finish){
            break;
        }

        Graph<int, string>::NeighborIterator end =
            graph.neighborsEnd(current);

        for(Graph<int, string>::NeighborIterator iterator = graph.neighborsBegin(current);
            iterator != end; iterator++){

            size_t neighbor = *iterator;
            int weight = graph.getEdgeLabel(current, neighbor);

            if(processed.get(neighbor)){
                continue;
            }

            long long newDistance = currentDistance + weight;

            if(newDistance < distance.get(neighbor)){
                distance.set(neighbor, newDistance);
                parent.set(neighbor, current);
                queue.push(QueueItem(newDistance, neighbor));
            }
        }
    }

    if(distance.get(finish) == infinity){
        cout << "path not found\n";
        return 0;
    }

    Vector<size_t> path;
    size_t current = finish;

    while(true){
        size_t index = path.size();

        path.resize(index + 1);
        path.set(index, current);

        if(current == start){
            break;
        }

        current = parent.get(current);
    }

    cout << "distance: " << distance.get(finish) << '\n';
    cout << "path: ";

    for(size_t i = path.size(); i > 0; i--){
        size_t vertex = path.get(i - 1);

        cout << graph.getVertexLabel(vertex);

        if(i > 1){
            cout << ' ';
        }
    }

    cout << '\n';

    return 0;
}
