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
    // Creates vector
    Vector() = default;

    // copy constructor
    Vector(const Vector &a)
    {
        resize(a.size_);
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = a.data_[i];
        }
    }

    // assignment operator
    Vector &operator=(const Vector &a)
    {
        if (this != &a)
        {
            Vector copy(a);
            swap(copy);
        }
        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector() = default;

    // Retrieves vector element with the specified index
    Data get(std::size_t index) const
    {
        check_index(index);
        return data_[index];
    }

    // Sets vector element with the specified index
    void set(std::size_t index, Data value)
    {
        check_index(index);
        data_[index] = std::move(value);
    }

    // Retrieves current vector size
    std::size_t size() const
    {
        return size_;
    }

    // Changes the vector size (may increase or decrease)
    // Repeated growth by one element costs O(1) per call on average.
    void resize(std::size_t size)
    {
        if (size > capacity_)
        {
            std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_;
            while (new_capacity < size)
            {
                if (new_capacity > std::numeric_limits<std::size_t>::max() / 2)
                {
                    new_capacity = size;
                    break;
                }
                new_capacity *= 2;
            }

            auto new_data = std::make_unique<Data[]>(new_capacity);
            for (std::size_t i = 0; i < size_; ++i)
            {
                new_data[i] = data_[i];
            }
            data_ = std::move(new_data);
            capacity_ = new_capacity;
        }
        else
        {
            for (std::size_t i = size; i < size_; ++i)
            {
                data_[i] = Data();
            }
        }
        size_ = size;
    }

    void swap(Vector &other) noexcept
    {
        data_.swap(other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

private:
    std::unique_ptr<Data[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void check_index(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Vector index is out of range");
        }
    }
};

#endif
