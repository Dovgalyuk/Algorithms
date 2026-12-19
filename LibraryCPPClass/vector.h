#ifndef VECTOR_H
#define VECTOR_H

#include <cstddef>

// Change it to desired type
typedef int Data;

class Vector
{
public:
    // Creates vector
    Vector();

    // Copy constructor
    Vector(const Vector& a);

    // Assignment operator
    Vector& operator=(const Vector& a);

    // Deletes vector
    ~Vector();

    // Retrieves vector element with the specified index
    Data get(size_t index) const;

    // Sets vector element with the specified index
    void set(size_t index, Data value);

    // Retrieves current vector size
    size_t size() const;

    // Changes the vector size
    void resize(size_t size);

    // Swaps two vectors
    void swap(Vector& other) noexcept;

private:
    void copyFrom(const Vector& a);

    Data* data;
    size_t length;
    size_t capacity;
};

#endif
