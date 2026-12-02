#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>
#include <stdexcept>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector(): count(0), capacity(0), data(nullptr)
    {
    }

    // copy constructor
    Vector(const Vector &a): Vector()
    {
        resize(a.count);

        for (size_t i = 0; i < a.count; i++) {
            data[i] = a.data[i];
        }
    }

    // assignment operator
    Vector &operator=(const Vector &a)
    {
        if (this == &a) return *this;

        resize(a.count);

        for (size_t i = 0; i < a.count; i++) {
            data[i] = a.data[i];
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
        if (index >= count) throw std::out_of_range("invalid index");

        return data[index];
    }

    Data& get(size_t index)
    {
        if (index >= count) throw std::out_of_range("invalid index");

        return data[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (index >= count) resize(index + 1);

        data[index] = value;
    }

    // Retrieves current vector size
    size_t size() const
    {
        return count;
    }

    // Changes the vector size (may increase or decrease)
    // Should be O(1) on average
    void resize(size_t size)
    {
        if (size > capacity) {
            size_t new_capacity = capacity == 0 ? 2 : capacity * 2;

            while (new_capacity < size) new_capacity = new_capacity * 2;

            Data* new_data = new Data[new_capacity]{};

            for (size_t i = 0; i < count; i++) {
                new_data[i] = data[i];
            }

            delete[] data;
            capacity = new_capacity;
            data = new_data;
        }
        for (size_t i = count; i < size; i++) {
            data[i] = Data{};
        }
        count = size;
    }

private:
    size_t count; // ;(
    size_t capacity;
    Data* data;
};

#endif
