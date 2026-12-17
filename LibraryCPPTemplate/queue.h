#ifndef QUEUE_TEMPLATE_H
#define QUEUE_TEMPLATE_H

#include "list.h"

using namespace std;

template <typename Data> class Queue
{
public:
    Queue() {}

    Queue(const Queue &a) { copyFrom_(a); }

    Queue &operator=(const Queue &a)
    {
        if (this != &a) {
            list_.clear();
            copyFrom_(a);
        }
        return *this;
    }

    ~Queue() {}

    void insert(Data data) { list_.insert_after(list_.last(), data); }

    Data get() const { return const_cast<List<Data>&>(list_).first()->data(); }

    void remove() { list_.erase_first(); }

    bool empty() const { return list_.empty(); }

private:
    List<Data> list_;

    void copyFrom_(const Queue &a)
    {
        List<Data> tmp = a.list_;
        for (auto* it = tmp.first(); it; it = it->next())
            list_.insert_after(list_.last(), it->data());
    }
};

#endif