#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>

using namespace std;

template <typename Data> class Vector
{
public:
    Vector() {}

    Vector(const Vector &a)
    {
        size_ = a.size_;
        cap_  = a.size_;
        data_ = cap_ ? new Data[cap_] : nullptr;
        for (size_t i = 0; i < size_; ++i) data_[i] = a.data_[i];
    }

    Vector &operator=(const Vector &a)
    {
        if (this != &a) {
            Data* nd = a.size_ ? new Data[a.size_] : nullptr;
            for (size_t i = 0; i < a.size_; ++i) nd[i] = a.data_[i];
            delete[] data_;
            data_ = nd;
            size_ = a.size_;
            cap_  = a.size_;
        }
        return *this;
    }

    ~Vector() { delete[] data_; }

    const Data& get(size_t index) const { return data_[index]; }
    Data&       get(size_t index)       { return data_[index]; }

    void set(size_t index, Data value) { data_[index] = value; }

    size_t size() const { return size_; }

    void resize(size_t size)
    {
        if (size <= cap_) {
            if (size > size_)
                for (size_t i = size_; i < size; ++i) data_[i] = Data{};
            size_ = size;
            return;
        }
        size_t newCap = cap_ ? cap_ : 1;
        while (newCap < size) newCap *= 2;
        Data* nd = new Data[newCap];
        for (size_t i = 0; i < size_; ++i) nd[i] = data_[i];
        for (size_t i = size_; i < size; ++i) nd[i] = Data{};
        delete[] data_;
        data_ = nd;
        cap_  = newCap;
        size_ = size;
    }

    void push_back(Data value) { resize(size_ + 1); data_[size_ - 1] = value; }

private:
    Data*   data_ = nullptr;
    size_t  size_ = 0;
    size_t  cap_  = 0;
};

#endif