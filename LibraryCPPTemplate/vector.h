#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>
#include <stdexcept>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector()
        : data(nullptr), length(0), capacity(0)
    {
    }

    // copy constructor
    Vector(const Vector& a)
        : data(a.capacity == 0 ? nullptr : new Data[a.capacity]()),
        length(a.length), capacity(a.capacity)
    {
        for (size_t i = 0; i < length; i++)
        {
            data[i] = a.data[i];
        }
    }

    // assignment operator
    Vector& operator=(const Vector& a)
    {
        if (this != &a)
        {
            Vector temp(a);
            swap(temp);
        }

        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        delete[] data;
    }

    // Retrieves vector element with the specified index
    Data get(size_t index) const
    {
        if (index >= length)
        {
            throw std::out_of_range("Vector index out of range");
        }

        return data[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (index >= length)
        {
            throw std::out_of_range("Vector index out of range");
        }

        data[index] = value;
    }

    // Retrieves current vector size
    size_t size() const
    {
        return length;
    }

    // Changes the vector size (may increase or decrease)
    // Should be O(1) on average
    void resize(size_t size)
    {
        if (size > capacity)
        {
            size_t newCapacity = capacity == 0 ? 1 : capacity;

            while (newCapacity < size)
            {
                newCapacity *= 2;
            }

            Data* newData = new Data[newCapacity]();

            for (size_t i = 0; i < length; i++)
            {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
        else
        {
            for (size_t i = length; i < size; i++)
            {
                data[i] = Data();
            }
        }

        length = size;
    }

private:
    // private data should be here
    Data* data;
    size_t length;
    size_t capacity;

    void swap(Vector& other) noexcept
    {
        Data* tempData = data;
        data = other.data;
        other.data = tempData;

        size_t tempLength = length;
        length = other.length;
        other.length = tempLength;

        size_t tempCapacity = capacity;
        capacity = other.capacity;
        other.capacity = tempCapacity;
    }
};

#endif
