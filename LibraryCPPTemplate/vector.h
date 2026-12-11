#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector()
    {
        size_ = 0;
        capacity_ = 2;
        array_ = new Data[2]{};
    }

    // copy constructor
    Vector(const Vector &a)
    {
        size_ = a.size_;
        capacity_ = a.capacity_;
        array_ = new Data[capacity_]{};

        for (size_t i = 0; i < size_; ++i)
        {
            array_[i] = a.array_[i];
        }
    }

    // assignment operator
    Vector &operator=(const Vector &a)
    {
        if(this == &a){
            return *this;
        }

        Data* newArray = new Data[a.capacity_]{};

        for(size_t i = 0; i < a.size_; i++){
            newArray[i] = a.array_[i];
        }

        delete[] this->array_;
        this->array_ = newArray;
        this->capacity_ = a.capacity_;
        this->size_ = a.size_;

        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        delete[] array_;
    }

    // Retrieves vector element with the specified index
    Data get(size_t index) const
    {
        if (index >= size_){
            throw std::out_of_range("index is out of range");
        }

        return array_[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (index >= size_){
            throw std::out_of_range("index is out of range");
        }

        array_[index] = value;
    }

    // Retrieves current vector size
    size_t size() const
    {
        return size_;
    }

    void swap(Vector &other) noexcept
    {
        using std::swap;
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
        swap(array_, other.array_);
    }

    // Changes the vector size (may increase or decrease)
    // Should be O(1) on average
    void resize(size_t newSize)
    {
        if(newSize > capacity_){
            size_t newCapacity = capacity_;
            while(newSize > newCapacity){
                newCapacity *= 2;
            }

            Data* newArray = new Data[newCapacity]{};

            for(size_t i = 0; i < size_; i++){
                newArray[i] = array_[i];
            }

            delete[] array_;
            array_ = newArray;
            size_ = newSize;
            capacity_ = newCapacity;

        }else if (newSize < size_){
            for (size_t i = newSize; i < size_; ++i)
            {
                array_[i] = Data{};
            }

            size_ = newSize;
        }else if(newSize > size_){
            for(size_t i = size_; i < newSize; i++){
                array_[i] = Data{};
            }

            size_ = newSize;
        }
    }

private:
    // private data should be here
    size_t size_;
    size_t capacity_;
    Data* array_;
};

#endif
