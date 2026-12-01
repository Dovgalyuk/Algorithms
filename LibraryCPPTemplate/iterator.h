
#ifndef ALGORITHMS_ITERATOR_H
#define ALGORITHMS_ITERATOR_H

template <typename Data>
class Iterator {
    public:
    virtual bool hasNext() const = 0;

    virtual Data next() = 0;

    virtual ~Iterator() = default;
};

#endif //ALGORITHMS_ITERATOR_H
