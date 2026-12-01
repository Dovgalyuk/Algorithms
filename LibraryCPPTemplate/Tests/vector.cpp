#include <iostream>
#include "vector.h"

typedef Vector<int> MyVector;

int main()
{
    MyVector vector;

    vector.resize(5);
    if (vector.size() != 5)
    {
        std::cout << "Invalid resize\n";
        return 1;
    }

    for (size_t i = 0 ; i < vector.size() ; ++i)
        vector.set(i, i);

    // it was clang self-assignment error
    /*
     * /Users/alman790/Desktop/Algorithms/LibraryCPPTemplate/Tests/vector.cpp:20:12: error: explicitly assigning value of variable of type 'MyVector'
     *    (aka 'Vector<int>') to itself [-Werror,-Wself-assign-overloaded]
     * 20 |     vector = vector;
     *    |     ~~~~~~ ^ ~~~~~~
     */

    MyVector* ptr = &vector;
    *ptr = *ptr;

    for (size_t i = 0 ; i < vector.size() ; ++i)
    {
        if (vector.get(i) != (int)i)
        {
            std::cout << "Invalid vector element " << i << "\n";
            return 1;
        }
    }

    vector.resize(10);
    if (vector.size() != 10)
    {
        std::cout << "Invalid resize\n";
        return 1;
    }

    std::cout << "Vector: ";
    for (size_t i = 0 ; i < vector.size() ; ++i)
        std::cout << vector.get(i) << " ";
    std::cout << "\n";

    vector.resize(3);
    if (vector.size() != 3)
    {
        std::cout << "Invalid resize\n";
        return 1;
    }

    for (size_t i = 0 ; i < vector.size() ; ++i)
    {
        if (vector.get(i) != (int)i)
        {
            std::cout << "Invalid vector element " << i << "\n";
            return 1;
        }
    }

    std::cout << "Vector: ";
    for (size_t i = 0 ; i < vector.size() ; ++i)
        std::cout << vector.get(i) << " ";
    std::cout << "\n";

    // Performance test
    for (int i = 1 ; i <= 10000000 ; ++i)
    {
        vector.resize(i);
        vector.set(i - 1, i);
    }

    MyVector copy = vector;

    for (int i = 0 ; i < 10000000 ; ++i)
    {
        if (vector.get(i) != copy.get(i))
        {
            std::cout << "Invalid copy element " << i << "\n";
            return 1;
        }
    }

    long long sum = 0;
    for (int i = 0 ; i < 10000000 ; ++i)
        sum += vector.get(i);

    std::cout << sum << "\n";
}
