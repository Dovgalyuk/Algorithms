#include "vector.h"
#include <string>

int main()
{
    Vector<std::string> values;
    values.append("a");
    values.append("b");
    values.append("c");
    Vector<std::string> copy;
    copy = values;
    values.erase(1);
    if (values.size() != 2 || values[1] != "c" || copy[1] != "b") return 1;
    values.resize(0);
    values.resize(3);
    if (!values[2].empty() || copy[2] != "c") return 1;
    try { values.erase(3); return 1; } catch (const std::out_of_range &) {}
    Vector<int> numbers;
    for (int i = 0; i < 100000; ++i) numbers.append(i);
    Vector<int> snapshot(numbers);
    numbers.set(99999, -1);
    for (int i = 0; i < 100000; ++i)
        if (snapshot.get(i) != i) return 1;
    return 0;
}
