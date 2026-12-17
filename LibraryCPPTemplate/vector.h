#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>
#include <memory>
#include <utility>

template <typename Data> class Vector
{
public:
    Vector() = default;

    Vector(const Vector &other)
    {
        resize(other.size());
        for (size_t i = 0; i < count; ++i)
            elements[i] = other[i];
    }

    Vector(Vector &&other) noexcept
    {
        swap(other);
    }

    Vector &operator=(Vector other)
    {
        swap(other);
        return *this;
    }

    Data get(size_t index) const { return elements[index]; }
    void set(size_t index, Data value) { elements[index] = std::move(value); }
    size_t size() const { return count; }

    // Access a stored list or matrix row without copying it.
    Data &operator[](size_t index) { return elements[index]; }
    const Data &operator[](size_t index) const { return elements[index]; }

    void resize(size_t size)
    {
        if (size > capacity)
        {
            size_t new_capacity = capacity * 2;
            if (new_capacity < size)
                new_capacity = size;

            std::unique_ptr<Data[]> data(new Data[new_capacity]());
            for (size_t i = 0; i < count; ++i)
                data[i] = std::move(elements[i]);

            elements = std::move(data);
            capacity = new_capacity;
        }

        // Release removed lists, strings or rows even when capacity stays the same.
        for (size_t i = size; i < count; ++i)
            elements[i] = Data();
        count = size;
    }

private:
    std::unique_ptr<Data[]> elements;
    size_t count = 0;
    size_t capacity = 0;

    void swap(Vector &other) noexcept
    {
        elements.swap(other.elements);
        std::swap(count, other.count);
        std::swap(capacity, other.capacity);
    }
};

#endif
