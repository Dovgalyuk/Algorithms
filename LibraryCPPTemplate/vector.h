#ifndef VECTOR_TEMPLATE_H
#define VECTOR_TEMPLATE_H

#include <cstddef>

template <typename Data> class Vector
{
public:
    // Creates vector
    Vector() = default;

    // copy constructor
    Vector(const Vector &a)
    {
        vec_size = a.vec_size;
        capacity = a.capacity;

        if (capacity > 0) {
            vector = new Data[capacity]{};

            for (size_t i = 0; i < vec_size; i++) {
                vector[i] = a.vector[i];
            }
        }
    }

    // assignment operator
    Vector &operator=(const Vector &a)
    {
        if (this == &a) {
            return *this;
        }

        Data *new_data = nullptr;

        if (a.capacity > 0) {
            new_data = new Data[a.capacity]{};

            for (size_t i = 0; i < a.vec_size; i++) {
                new_data[i] = a.vector[i];
            }
        }

        delete[] vector;

        vector = new_data;
        capacity = a.capacity;
        vec_size = a.vec_size;

        return *this;
    }

    // Deletes vector structure and internal data
    ~Vector()
    {
        delete[] vector;
    }

    // Retrieves vector element with the specified index
    Data get(size_t index) const
    {
        if (size() <= index) {
            return Data();
        }

        return vector[index];
    }

    // Sets vector element with the specified index
    void set(size_t index, Data value)
    {
        if (size() <= index) {
            resize(index + 1);
        }

        vector[index] = value;
    }

    // Retrieves current vector size
    size_t size() const
    {
        return vec_size;
    }

    // Changes the vector size (may increase or decrease)
    // Should be O(1) on average
    void resize(size_t size)
    {
        if (size > capacity) {
            size_t new_capacity = size*2;
            Data *new_data = new Data[new_capacity]{};

            if (vector != nullptr) {
                for (size_t i = 0; i < vec_size; i++) {
                    new_data[i] = vector[i];
                }

                delete[] vector;
            }

            vector = new_data;
            capacity = new_capacity;
        }

        vec_size = size;
    }

private:
    size_t vec_size = 0;
    size_t capacity = 0;
    Data *vector = nullptr;
};

#endif
