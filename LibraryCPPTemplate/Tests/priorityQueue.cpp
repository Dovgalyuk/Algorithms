#include <iostream>
#include "priorityQueue.h"

typedef PriorityQueue<int> MyPriorityQueue;

int main()
{
    MyPriorityQueue *queue = new MyPriorityQueue();

    if (!queue->empty())
    {
        std::cout << "Queue is not empty\n";
        return 1;
    }

    queue->insert(5);
    queue->insert(3);
    queue->insert(8);
    queue->insert(1);
    queue->insert(4);

    *queue = *queue;

    int expected[] = {1, 3, 4, 5, 8};

    for (int i = 0; i < 5; i++)
    {
        if (queue->empty() || queue->get() != expected[i])
        {
            std::cout << "Invalid queue element\n";
            return 1;
        }

        std::cout << "Get: " << queue->get() << "\n";
        queue->remove();
    }

    if (!queue->empty())
    {
        std::cout << "Queue is not empty after removal\n";
        return 1;
    }

    queue->insert(5);
    queue->insert(-3);
    queue->insert(5);
    queue->insert(0);

    int duplicates[] = {-3, 0, 5, 5};

    for (int i = 0; i < 4; i++)
    {
        if (queue->empty() || queue->get() != duplicates[i])
        {
            std::cout << "Invalid element priority\n";
            return 1;
        }

        std::cout << "Get: " << queue->get() << "\n";
        queue->remove();
    }

    for (int i = 1000000; i >= 1; i--)
    {
        queue->insert(i);
    }

    MyPriorityQueue copy(*queue);

    for (int i = 1; i <= 1000000; i++)
    {
        if (copy.empty())
        {
            std::cout << "Unexpected empty queue\n";
            return 1;
        }

        if (copy.get() != i)
        {
            std::cout << "Get error: " << i
                      << " " << copy.get() << "\n";
            return 1;
        }

        copy.remove();
    }

    if (!copy.empty() || queue->empty() || queue->get() != 1)
    {
        std::cout << "Copy error\n";
        return 1;
    }

    MyPriorityQueue assigned;
    assigned = *queue;

    assigned.remove();

    if (assigned.get() != 2 || queue->get() != 1)
    {
        std::cout << "Assignment error\n";
        return 1;
    }

    delete queue;

    std::cout << "All priority queue tests passed\n";

    return 0;
}