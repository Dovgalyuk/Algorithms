#include "priority_queue.h"
#include <iostream>
#include <queue>
#include <random>
#include <vector>

using namespace std;

void check(bool condition, const char *message)
{
    if (!condition) throw runtime_error(message);
}

struct Node {
    int weight;
};

struct CompareNodes {
    bool operator()(const Node *a, const Node *b) const
    {
        return a->weight < b->weight;
    }
};

int main()
{
    try {
        Vector<int> checked_vector;
        checked_vector.resize(1);
        checked_vector.at(0) = 42;
        bool too_large = false;
        try {
            checked_vector.resize(numeric_limits<size_t>::max() / sizeof(int) + 1);
        } catch (const length_error &) {
            too_large = true;
        }
        check(too_large, "oversized resize must throw");
        check(checked_vector.size() == 1 && checked_vector.at(0) == 42,
              "failed resize changed vector");

        PriorityQueue<int> queue;
        check(queue.empty() && queue.size() == 0, "wrong empty queue");

        bool caught = false;
        try { queue.top(); }
        catch (const out_of_range &) { caught = true; }
        check(caught, "top must throw for empty queue");

        caught = false;
        try { queue.pop(); }
        catch (const out_of_range &) { caught = true; }
        check(caught, "pop must throw for empty queue");

        queue.push(7);
        check(queue.top() == 7 && queue.size() == 1, "wrong single element");
        queue.pop();
        check(queue.empty(), "single element was not removed");

        int values[] = {8, 3, -2, 3, 0, 9, -5};
        int expected[] = {-5, -2, 0, 3, 3, 8, 9};
        for (int value : values) queue.push(value);
        for (size_t i = 0; i < 7; i++) {
            check(queue.size() == 7 - i, "wrong size");
            check(queue.top() == expected[i], "wrong extraction order");
            queue.pop();
        }
        check(queue.empty(), "queue is not empty after extraction");

        queue.push(4);
        queue.push(queue.top());
        check(queue.size() == 2 && queue.top() == 4, "push with own reference failed");
        queue.pop();
        check(queue.top() == 4, "duplicate was lost");

        PriorityQueue<int> copy(queue);
        copy.push(1);
        check(queue.size() == 1 && queue.top() == 4, "copy changed original");
        PriorityQueue<int> assigned;
        assigned.push(-10);
        assigned = copy;
        copy.pop();
        check(assigned.size() == 2 && assigned.top() == 1, "assignment is not independent");

        PriorityQueue<int, greater<int>> maximum;
        for (int value : values) maximum.push(value);
        for (size_t i = 7; i > 0; i--) {
            check(maximum.top() == expected[i - 1], "wrong custom comparison");
            maximum.pop();
        }

        Node nodes[] = {{9}, {2}, {5}};
        PriorityQueue<Node *, CompareNodes> pointers;
        for (Node &node : nodes) pointers.push(&node);
        for (int weight : {2, 5, 9}) {
            check(pointers.top()->weight == weight, "wrong node priority");
            pointers.pop();
        }

        PriorityQueue<int> actual;
        priority_queue<int, vector<int>, greater<int>> reference;
        mt19937 random(53);
        for (int i = 0; i < 20000; i++) {
            if (reference.empty() || random() % 3 != 0) {
                int value = static_cast<int>(random() % 201) - 100;
                actual.push(value);
                reference.push(value);
            } else {
                actual.pop();
                reference.pop();
            }
            check(actual.size() == reference.size(), "random size mismatch");
            check(actual.empty() == reference.empty(), "random empty mismatch");
            if (!reference.empty()) {
                check(actual.top() == reference.top(), "random top mismatch");
            }
        }
        while (!reference.empty()) {
            check(actual.top() == reference.top(), "final order mismatch");
            actual.pop();
            reference.pop();
        }
        check(actual.empty(), "random queue is not empty");
        cout << "All priority queue tests passed\n";
    } catch (const exception &error) {
        cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
