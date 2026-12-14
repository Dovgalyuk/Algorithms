
#ifndef ITERATOR_TEMPLATE_H
#define ITERATOR_TEMPLATE_H

template <typename Data>
class Iterator {
public:
    virtual bool hasNext() const = 0;

    virtual Data next() = 0;

    virtual ~Iterator() = default;
};

#endif //ITERATOR_TEMPLATE_H