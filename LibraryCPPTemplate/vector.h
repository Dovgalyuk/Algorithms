#pragma once
#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

template<class Data>
class Vector
{
    std::unique_ptr<Data[]> elements;
    std::size_t length = 0;
    std::size_t capacity = 0;

    void reserve(std::size_t requested)
    {
        if (requested <= capacity) return;
        std::size_t newCapacity = requested;
        if (capacity <= std::numeric_limits<std::size_t>::max() / 2)
        {
            std::size_t doubled = capacity * 2;
            if (doubled > requested) newCapacity = doubled;
        }

        auto replacement = std::make_unique<Data[]>(newCapacity);
        for (std::size_t i = 0; i < length; ++i)
            replacement[i] = std::move_if_noexcept(elements[i]);
        elements = std::move(replacement);
        capacity = newCapacity;
    }

public:
    Vector() = default;
    Vector(const Vector &other)
    {
        resize(other.length);
        for (std::size_t i = 0; i < length; ++i) elements[i] = other.elements[i];
    }
    Vector(Vector &&other) noexcept
        : elements(std::move(other.elements)), length(other.length), capacity(other.capacity)
    {
        other.length = 0;
        other.capacity = 0;
    }
    Vector &operator=(Vector other) noexcept
    {
        elements.swap(other.elements);
        std::swap(length, other.length);
        std::swap(capacity, other.capacity);
        return *this;
    }
    std::size_t size() const { return length; }
    void resize(std::size_t count)
    {
        reserve(count);
        for (std::size_t i = count; i < length; ++i) elements[i] = Data{};
        length = count;
    }
    Data &operator[](std::size_t i)
    {
        if (i >= length) throw std::out_of_range("vector index");
        return elements[i];
    }
    const Data &operator[](std::size_t i) const
    {
        if (i >= length) throw std::out_of_range("vector index");
        return elements[i];
    }
    Data get(std::size_t i) const { return (*this)[i]; }
    void set(std::size_t i, Data value) { (*this)[i] = std::move(value); }
    void append(Data value)
    {
        if (length == std::numeric_limits<std::size_t>::max()) throw std::length_error("vector size");
        reserve(length + 1);
        elements[length] = std::move(value);
        ++length;
    }
    void erase(std::size_t i)
    {
        if (i >= length) throw std::out_of_range("vector index");
        for (std::size_t next = i + 1; next < length; ++next)
            elements[next - 1] = std::move(elements[next]);
        resize(length - 1);
    }
};
