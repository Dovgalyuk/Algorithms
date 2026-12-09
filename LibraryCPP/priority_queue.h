#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "vector.h"
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>

template <typename Data, typename Compare = std::less<Data>>
class PriorityQueue {
public:
    PriorityQueue() = default;

    void push(const Data &value)
    {
        size_t index = data.size();
        if (index >= std::numeric_limits<size_t>::max() / sizeof(Data)) {
            throw std::length_error("queue is too large");
        }
        Data saved = value;

        data.resize(index + 1);
        data.at(index) = saved;
        sift_up(index);
    }
    void pop()
    {
        if (empty()) {
            throw std::out_of_range("queue is empty");
        }

        size_t last = data.size() - 1;

        if (last == 0) {
            data.resize(0);
            return;
        }

        data.at(0) = data.at(last);
        data.resize(last);
        sift_down(0);
    }
    bool empty() const
    {
        return data.size() == 0;
    }

    size_t size() const
    {
        return data.size();
    }

    const Data &top() const
    {
        if (empty()) {
            throw std::out_of_range("queue is empty");
        }
        return data.at(0);
    }

private:
    Vector<Data> data;
    Compare compare;

    void sift_up(size_t index)
    {
        while (index > 0) {
            size_t parent = (index - 1) / 2;

            if (!compare(data.at(index), data.at(parent))) {
                break;
            }

            std::swap(data.at(index), data.at(parent));
            index = parent;
        }
    }
    void sift_down(size_t index)
    {
        size_t count = data.size();

        while (index < count / 2) {
            size_t left = 2 * index + 1;
            size_t right = left + 1;
            size_t best = left;

            if (right < count &&
                compare(data.at(right), data.at(left))) {
                best = right;
            }

            if (!compare(data.at(best), data.at(index))) {
                break;
            }

            std::swap(data.at(index), data.at(best));
            index = best;
        }
    }
};

#endif
