#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>
#include <stdexcept>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector() : data_(nullptr), size_(0), capacity_(0) {}

    // copy constructor
    Vector(const Vector &other) : data_(nullptr), size_(0), capacity_(0)
    {
        resize(other.size_);
        for (size_t i = 0; i < size_; i++) 
            data_[i] = other.data_[i];
    }

    // assignment operator
    Vector &operator=(const Vector &other)
    {
        if (this != &other) {
            resize(other.size_);
            for (size_t i = 0; i < size_; i++)
                data_[i] = other.data_[i];
        }
        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        delete[] data_;
    }

    // Retrieves vector element with the specified index
    Data &get(size_t index)
    {
        if (index >= size_)
            throw std::out_of_range("Vector::get");

        return data_[index];
    }

    const Data &get(size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("Vector::get");
        return data_[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (index >= size_)
            throw std::out_of_range("Vector::set");

        data_[index] = value;
    }

    // Retrieves current vector size
    size_t size() const
    {
        return size_;
    }

    // Changes the vector size (may increase or decrease)
    // Should be O(1) on average
    void resize(size_t size)
    {
        if (size > capacity_) {
            size_t new_capacity = capacity_ * 2;
            if (new_capacity < size) 
                new_capacity = size;
            
            Data *new_data = new Data[new_capacity];
            for (size_t i = 0; i < size_; i++) {
                new_data[i] = data_[i];
            }
            delete[] data_;
            data_ = new_data;
            capacity_ = new_capacity;
        }

        for (size_t i = size_; i < size; i++)
            data_[i] = Data();

        size_ = size;
    }
    
    // Adds a new element to the end of the vector
    void push_back(Data value) 
    {
        resize(size_ + 1);
        data_[size_ - 1] = value;
    }

    // Removes the element with the specified index, the elements after it
    void erase(size_t index) 
    {
        if (index >= size_)
            throw std::out_of_range("Vector::erase");
            
        for (size_t i = index; i < size_ - 1; i++) 
            data_[i] = data_[i + 1];

        resize(size_ - 1);
    }
private:
    Data *data_;
    size_t size_;
    size_t capacity_;
};

#endif
