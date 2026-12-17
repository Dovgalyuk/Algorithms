#ifndef LIST_TEMPLATE_H
#define LIST_TEMPLATE_H

using namespace std;

template <typename Data> class List
{
public:
    class Item
    {
    public:
        Item *next() { return next_; }
        Item *prev() { return prev_; }
        const Data& data() const { return data_; }

        Item(const Data& d, Item* p = nullptr, Item* n = nullptr)
            : data_(d), prev_(p), next_(n) {}

    private:
        friend class List;
        Data  data_;
        Item* prev_ = nullptr;
        Item* next_ = nullptr;
    };

    List() {}

    List(const List &a)
    {
        for (Item* it = a.head_; it; it = it->next_)
            insert_after(tail_, it->data_);
    }

    List &operator=(const List &a)
    {
        if (this != &a) {
            clear();
            for (Item* it = a.head_; it; it = it->next_)
                insert_after(tail_, it->data_);
        }
        return *this;
    }

    ~List() { clear(); }

    Item *first() const { return head_; }
    Item *last()  const { return tail_; }

    Item *insert(Data data)
    {
        Item* it = new Item(data, nullptr, head_);
        if (head_) head_->prev_ = it;
        else       tail_ = it;
        head_ = it;
        return it;
    }

    Item *insert_after(Item *item, Data data)
    {
        if (!item) return insert(data);
        Item* it = new Item(data, item, item->next_);
        if (item->next_) item->next_->prev_ = it;
        else             tail_ = it;
        item->next_ = it;
        return it;
    }

    Item *erase_first()
    {
        if (!head_) return nullptr;
        Item* nx = head_->next_;
        if (nx) nx->prev_ = nullptr;
        else    tail_ = nullptr;
        delete head_;
        head_ = nx;
        return head_;
    }

    Item *erase_next(Item *item)
    {
        Item* victim = item ? item->next_ : head_;
        if (!victim) return nullptr;

        Item* nx = victim->next_;
        Item* pv = victim->prev_;

        if (pv) pv->next_ = nx;
        else    head_ = nx;

        if (nx) nx->prev_ = pv;
        else    tail_ = pv;

        delete victim;
        return nx;
    }

    void clear() { while (head_) erase_first(); }

    bool empty() const { return head_ == nullptr; }

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
};

#endif