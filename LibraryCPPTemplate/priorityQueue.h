#ifndef ALGORITHMS_PRIORITYQUEUE_H
#define ALGORITHMS_PRIORITYQUEUE_H

#include "vector.h"

template<typename Data> class PriorityQueue {
public:
    PriorityQueue() = default;

    PriorityQueue(const PriorityQueue &a) = default;

    PriorityQueue &operator=(const PriorityQueue &a) = default;

    ~PriorityQueue() = default;

    Data get() const{
        return heap.get(0);
    }

    bool empty() const{
        return heap.size() == 0;
    }

    void insert(Data data) {
        size_t index = heap.size();

        heap.set(index,data);

        sift_up(index);
    }

    void remove() {
        if (empty()) {
            return;
        }

        heap.set(0, heap.get(heap.size() - 1));
        heap.resize(heap.size() - 1);

        sift_down(0);
    }

private:
    Vector<Data> heap;

    void swap(size_t first, size_t second)
    {
        Data temp = heap.get(first);

        heap.set(first, heap.get(second));
        heap.set(second, temp);
    }

    void sift_up(size_t index) {
        while (index > 0) {
            size_t parent = (index - 1)/2;

            if (heap.get(index) < heap.get(parent)) {
                swap(index,parent);
                index = parent;
            } else {
                break;
            }
        }
    }

    void sift_down(size_t index) {
        while (2*index + 1 < heap.size()) {
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;

            size_t small = left;

            if (right < heap.size() && heap.get(right) < heap.get(left)) {
                small = right;
            }

            if (heap.get(small) < heap.get(index)) {
                swap(index, small);
                index = small;
            } else {
                break;
            }
        }
    }
};

#endif //ALGORITHMS_PRIORITYQUEUE_H
