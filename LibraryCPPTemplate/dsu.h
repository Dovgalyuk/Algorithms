#ifndef ALGORITHMS_DSU_H
#define ALGORITHMS_DSU_H

#include <cstddef>
#include "vector.h"

class  DSU {
private:
    Vector<size_t> parent;
    Vector<size_t> rank;

public:
    explicit DSU(size_t n) {
        for (size_t i = 0; i < n; i++) {
            parent.set(i,i);
            rank.set(i,0);
        }
    }

    size_t find(size_t x) {
        if (parent.get(x) != x) parent.set(x,find(parent.get(x)));

        return parent.get(x);
    }

    bool unite(size_t a, size_t b) {
        a = find(a);
        b = find(b);

        if (a == b) return false;

        if (rank.get(a) < rank.get(b)) parent.set(a,b);

        else if (rank.get(a) > rank.get(b)) parent.set(b,a);

        else {
            parent.set(b,a);
            rank.set(a, rank.get(a) + 1);
        }

        return true;
    }
};

#endif //ALGORITHMS_DSU_H
