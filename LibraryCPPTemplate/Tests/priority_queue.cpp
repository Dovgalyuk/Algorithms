#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "priority_queue.h"

void check(bool condition, const char *message)
{
    if (!condition)
        throw std::runtime_error(message);
}

struct Candidate
{
    std::string name;
    int weight;

    Candidate() : name(), weight(0) {}
    Candidate(const std::string &n, int w) : name(n), weight(w) {}

    bool operator<(const Candidate &other) const { return weight < other.weight; }
};

void test_empty()
{
    bool thrown;
    PriorityQueue<int> queue;
    check(queue.empty(), "New queue is empty");
    check(queue.size() == 0, "New queue has size 0");
    thrown = false;
    try { queue.top(); }
    catch (const std::out_of_range &) { thrown = true; }
    check(thrown, "Top of empty queue");
    queue.pop();
    check(queue.empty(), "Pop of empty queue does nothing");
}

void test_order()
{
    PriorityQueue<int> queue;
    queue.push(5);
    check(queue.top() == 5 && queue.size() == 1, "First push");
    queue.push(3);
    check(queue.top() == 3, "Smaller element becomes top");
    queue.push(8);
    check(queue.top() == 3, "Bigger element does not become top");
    queue.push(1);
    check(queue.top() == 1 && queue.size() == 4, "Smallest element becomes top");

    check(queue.top() == 1, "Top does not remove element");
    queue.pop();
    check(queue.top() == 3 && queue.size() == 3, "After first pop");
    queue.pop();
    check(queue.top() == 5, "After second pop");
    queue.pop();
    check(queue.top() == 8, "After third pop");
    queue.pop();
    check(queue.empty(), "All elements removed");
}

void test_duplicates()
{
    PriorityQueue<int> queue;
    queue.push(2);
    queue.push(2);
    queue.push(1);
    queue.push(2);
    queue.push(1);
    int expected[] = {1, 1, 2, 2, 2};
    for (int value : expected)
    {
        check(queue.top() == value, "Duplicates order");
        queue.pop();
    }
    check(queue.empty(), "Duplicates removed");
}

void test_sorted_inputs()
{
    PriorityQueue<int> up;
    PriorityQueue<int> down;
    for (int i = 0; i < 50; i++)
    {
        up.push(i);
        down.push(49 - i);
    }
    for (int i = 0; i < 50; i++)
    {
        check(up.top() == i, "Ascending input");
        check(down.top() == i, "Descending input");
        up.pop();
        down.pop();
    }
}

void test_random()
{
    PriorityQueue<int> queue;
    srand(1);
    for (int i = 0; i < 1000; i++)
        queue.push(rand() % 100);
    check(queue.size() == 1000, "Random size");

    int previous = -1;
    while (!queue.empty())
    {
        check(queue.top() >= previous, "Random order");
        previous = queue.top();
        queue.pop();
    }
}

void test_interleaved()
{
    PriorityQueue<int> queue;
    queue.push(10);
    queue.push(4);
    check(queue.top() == 4, "Interleaved 1");
    queue.pop();
    queue.push(7);
    queue.push(2);
    check(queue.top() == 2, "Interleaved 2");
    queue.pop();
    check(queue.top() == 7, "Interleaved 3");
    queue.pop();
    queue.pop();
    check(queue.empty(), "Interleaved end");

    queue.push(1);
    check(queue.top() == 1 && queue.size() == 1, "Reuse after emptying");
}

void test_other_types()
{
    PriorityQueue<std::string> words;
    words.push("pear");
    words.push("apple");
    words.push("orange");
    check(words.top() == "apple", "Strings");
    words.pop();
    check(words.top() == "orange", "Strings after pop");

    PriorityQueue<Candidate> candidates;
    candidates.push(Candidate("far", 9));
    candidates.push(Candidate("near", 2));
    candidates.push(Candidate("middle", 5));
    check(candidates.top().name == "near", "Candidates by weight");
    candidates.pop();
    check(candidates.top().name == "middle", "Candidates after pop");
    candidates.pop();
    check(candidates.top().name == "far" && candidates.size() == 1, "Last candidate");
}

int main()
{
    try
    {
        test_empty();
        test_order();
        test_duplicates();
        test_sorted_inputs();
        test_random();
        test_interleaved();
        test_other_types();
    }
    catch (const std::exception &error)
    {
        std::cerr << "Test failed: " << error.what() << '\n';
        return 1;
    }
    std::cout << "PriorityQueue tests passed\n";
    return 0;
}
