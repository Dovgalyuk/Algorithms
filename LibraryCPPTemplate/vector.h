#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector() : data_(nullptr), size_(0), capacity_(0)
    {
    }

    // copy constructor
    Vector(const Vector &a) : data_(nullptr), size_(0), capacity_(0)
    {
        const size_t newSize = a.size_;
        if (newSize > 0)
        {
            data_ = new Data[newSize]();
            for (size_t i = 0; i < newSize; ++i)
            {
                data_[i] = a.data_[i];
            }
            size_ = newSize;
            capacity_ = newSize;
        }
    }

    // assignment operator
    Vector &operator=(const Vector &a)
    {
        if (this == &a)
        {
            return *this;
        }

        const size_t count = a.size_;
        Data* newData = nullptr;
        if (count > 0)
        {
            newData = new Data[count]();
            for (size_t i = 0; i < count; ++i)
            {
                newData[i] = a.data_[i];
            }
        }

        delete[] data_;
        data_ = newData;
        size_ = count;
        capacity_ = count;
        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        delete[] data_;
    }

    // Retrieves vector element with the specified index
    Data get(size_t index) const
    {
        return data_[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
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
        if (size > capacity_)
        {
            size_t newCapacity = capacity_ * 2;
            if (newCapacity < size)
            {
                newCapacity = size;
            }

            Data* newData = new Data[newCapacity]();
            const size_t count = (size_ < newCapacity) ? size_ : newCapacity;
            for (size_t i = 0; i < count; ++i)
            {
                newData[i] = data_[i];
            }

            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }
        else
        {
            for (size_t i = size_; i < size; ++i)
            {
                data_[i] = Data();
            }
        }

        size_ = size;
    }

private:
    Data* data_;
    size_t size_;
    size_t capacity_;
    // private data should be here
};

#endif
