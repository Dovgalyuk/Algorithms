#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>

template <typename Data> class Vector
{
public:
    // создаёт вектор
    Vector() : data_(nullptr), size_(0), capacity_(0)
    {
    }

    // конструктор копирования
    Vector(const Vector &a) : data_(nullptr), size_(a.size_), capacity_(a.size_)
    {
        if (capacity_ > 0)
        {
            data_ = new Data[capacity_]();
            for (size_t i = 0; i < size_; ++i)
            {
                data_[i] = a.data_[i];
            }
        }
    }

    // оператор присваивания
    Vector &operator=(const Vector &a)
    {
        if (this != &a)
        {
            Data *newData = nullptr;
            if (a.size_ > 0)
            {
                newData = new Data[a.size_]();
                for (size_t i = 0; i < a.size_; ++i)
                {
                    newData[i] = a.data_[i];
                }
            }
            delete[] data_;
            data_ = newData;
            size_ = a.size_;
            capacity_ = a.size_;
        }
        return *this;
    }

    // удаляет вектор и внутренние данные
    ~Vector()
    {
        delete[] data_;
    }

    // возвращает элемент вектора по указанному индексу
    Data get(size_t index) const
    {
        return data_[index];
    }

    // задаёт элемент вектора по указанному индексу
    void set(size_t index, Data value)
    {
        data_[index] = value;
    }

    // возвращает текущий размер вектора
    size_t size() const
    {
        return size_;
    }

    // изменяет размер вектора (может увеличивать или уменьшать)
    // должен работать за O(1) в среднем
    void resize(size_t size)
    {
        if (size > capacity_)
        {
            size_t newCapacity = capacity_ == 0 ? 1 : capacity_;
            while (newCapacity < size)
            {
                newCapacity *= 2;
            }
            Data *newData = new Data[newCapacity]();
            for (size_t i = 0; i < size_; ++i)
            {
                newData[i] = data_[i];
            }
            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }
        else if (size > size_)
        {
            for (size_t i = size_; i < size; ++i)
            {
                data_[i] = Data();
            }
        }
        size_ = size;
    }

private:
    Data *data_;
    size_t size_;
    size_t capacity_;
};

#endif
