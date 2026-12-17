#ifndef GRAPH_ITERATOR_TEMPLATE_H
#define GRAPH_ITERATOR_TEMPLATE_H

#include "../LibraryCPPTemplate/graph.h"

using namespace std;

template <typename VL, typename EL>
class NeighborIterator {
public:
    using Edge = typename Graph<VL, EL>::Edge;
    using Item = typename List<Edge>::Item;

    NeighborIterator() = default;
    explicit NeighborIterator(Item* it) : it_(it) {}

    const Edge& operator*()  const { return it_->data(); }
    const Edge* operator->() const { return &it_->data(); }

    NeighborIterator& operator++() { it_ = it_->next(); return *this; }
    NeighborIterator  operator++(int) { auto t = *this; ++(*this); return t; }

    bool operator==(const NeighborIterator& o) const { return it_ == o.it_; }
    bool operator!=(const NeighborIterator& o) const { return it_ != o.it_; }

private:
    Item* it_ = nullptr;
};

template <typename VL, typename EL>
NeighborIterator<VL, EL> beginNeighbors(Graph<VL, EL>& g, const string& v) {
    return NeighborIterator<VL, EL>(g.neighbors(v).first());
}

template <typename VL, typename EL>
NeighborIterator<VL, EL> endNeighbors(Graph<VL, EL>&, const string&) {
    return NeighborIterator<VL, EL>(nullptr);
}

#endif