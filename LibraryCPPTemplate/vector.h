#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename Data> class Vector
{
public:
    Vector() : data_(nullptr), size_(0), capacity_(0) {}
    Vector(const Vector &a) : Vector()
    {
        std::unique_ptr<Data[]> copy(new Data[a.size_]());
        for (size_t i = 0; i < a.size_; i++) copy[i] = a.data_[i];
        data_ = copy.release();
        size_ = capacity_ = a.size_;
    }
    Vector &operator=(const Vector &a)
    {
        if (this != &a) { Vector copy(a); swap(copy); }
        return *this;
    }
    ~Vector() { delete[] data_; }
    void swap(Vector &a) noexcept
    {
        std::swap(data_, a.data_);
        std::swap(size_, a.size_);
        std::swap(capacity_, a.capacity_);
    }
    Data &operator[](size_t index)
    {
        if (index >= size_) throw std::out_of_range("Vector index");
        return data_[index];
    }
    const Data &operator[](size_t index) const
    {
        if (index >= size_) throw std::out_of_range("Vector index");
        return data_[index];
    }
    Data get(size_t index) const { return (*this)[index]; }
    void set(size_t index, Data value) { (*this)[index] = value; }
    size_t size() const { return size_; }
    // Growing by one element is amortized O(1); a large resize is linear.
    void resize(size_t size)
    {
        if (size > capacity_)
        {
            size_t limit = std::numeric_limits<size_t>::max() / sizeof(Data);
            if (size > limit) throw std::length_error("Vector size");
            size_t capacity = capacity_ == 0 ? 1 : capacity_;
            while (capacity < size)
            {
                if (capacity > limit / 2) { capacity = size; break; }
                capacity *= 2;
            }
            std::unique_ptr<Data[]> grown(new Data[capacity]());
            for (size_t i = 0; i < size_; i++) grown[i] = data_[i];
            delete[] data_;
            data_ = grown.release();
            capacity_ = capacity;
        }
        for (size_t i = size_; i < size; i++) data_[i] = Data();
        size_ = size;
    }
private:
    Data *data_;
    size_t size_;
    size_t capacity_;
};
#endif
