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
    Vector()
        : data_(nullptr), size_(0), capacity_(0)
    {
    }

    // copy constructor
    Vector(const Vector &a)
        : data_(nullptr), size_(0), capacity_(0)
    {
        if (a.size_ == 0)
            return;

        data_ = allocator_traits::allocate(allocator_, a.size_);
        capacity_ = a.size_;

        try
        {
            for (; size_ < a.size_; ++size_)
                allocator_traits::construct(allocator_, data_ + size_, a.data_[size_]);
        }
        catch (...)
        {
            destroy_elements();
            allocator_traits::deallocate(allocator_, data_, capacity_);
            data_ = nullptr;
            capacity_ = 0;
            throw;
        }
    }

    Vector(Vector &&a) noexcept
        : data_(a.data_), size_(a.size_), capacity_(a.capacity_)
    {
        a.data_ = nullptr;
        a.size_ = 0;
        a.capacity_ = 0;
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

    Vector &operator=(Vector &&a) noexcept
    {
        if (this != &a)
        {
            destroy_elements();
            if (data_ != nullptr)
                allocator_traits::deallocate(allocator_, data_, capacity_);

            data_ = a.data_;
            size_ = a.size_;
            capacity_ = a.capacity_;

            a.data_ = nullptr;
            a.size_ = 0;
            a.capacity_ = 0;
        }
        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        destroy_elements();
        if (data_ != nullptr)
            allocator_traits::deallocate(allocator_, data_, capacity_);
    }

    // Retrieves vector element with the specified index
    Data get(size_t index) const
    {
        if (index >= size_)
            throw std::out_of_range("Vector index is out of range");
        return data_[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (index >= size_)
            throw std::out_of_range("Vector index is out of range");
        data_[index] = std::move(value);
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
        if (size < size_)
        {
            for (size_t i = size_; i > size; --i)
                allocator_traits::destroy(allocator_, data_ + i - 1);
            size_ = size;
            return;
        }

        if (size == size_)
            return;

        if (size > capacity_)
            reserve(growth_capacity(size));

        size_t old_size = size_;
        try
        {
            for (; size_ < size; ++size_)
                allocator_traits::construct(allocator_, data_ + size_);
        }
        catch (...)
        {
            for (size_t i = size_; i > old_size; --i)
                allocator_traits::destroy(allocator_, data_ + i - 1);
            size_ = old_size;
            throw;
        }
    }

private:
    using Allocator = std::allocator<Data>;
    using allocator_traits = std::allocator_traits<Allocator>;

    Allocator allocator_;
    Data *data_;
    size_t size_;
    size_t capacity_;

    size_t growth_capacity(size_t required) const
    {
        size_t new_capacity = capacity_ == 0 ? 1 : capacity_;
        while (new_capacity < required)
        {
            if (new_capacity > std::numeric_limits<size_t>::max() / 2)
                return required;
            new_capacity *= 2;
        }
        return new_capacity;
    }

    void reserve(size_t new_capacity)
    {
        Data *new_data = allocator_traits::allocate(allocator_, new_capacity);
        size_t constructed = 0;

        try
        {
            for (; constructed < size_; ++constructed)
            {
                allocator_traits::construct(
                    allocator_,
                    new_data + constructed,
                    std::move_if_noexcept(data_[constructed])
                );
            }
        }
        catch (...)
        {
            for (size_t i = constructed; i > 0; --i)
                allocator_traits::destroy(allocator_, new_data + i - 1);
            allocator_traits::deallocate(allocator_, new_data, new_capacity);
            throw;
        }

        destroy_elements();
        if (data_ != nullptr)
            allocator_traits::deallocate(allocator_, data_, capacity_);

        data_ = new_data;
        size_ = constructed;
        capacity_ = new_capacity;
    }

    void destroy_elements() noexcept
    {
        for (size_t i = size_; i > 0; --i)
            allocator_traits::destroy(allocator_, data_ + i - 1);
        size_ = 0;
    }

    void swap(Vector &a) noexcept
    {
        using std::swap;
        swap(data_, a.data_);
        swap(size_, a.size_);
        swap(capacity_, a.capacity_);
    }
};

#endif
