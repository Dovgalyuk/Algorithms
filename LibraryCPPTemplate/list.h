#ifndef LIST_TEMPLATE_H
#define LIST_TEMPLATE_H

#include <utility>

template <typename Data> class List
{
public:
    class Item
    {
        friend class List;

    public:
        Item *next() { return next_item; }
        const Item *next() const { return next_item; }
        Item *prev() { return previous; }
        Data &data() { return value; }
        const Data &data() const { return value; }

    private:
        Item(const Data &data, Item *before, Item *after)
            : value(data), previous(before), next_item(after)
        {
        }

        Data value;
        Item *previous;
        Item *next_item;
    };

    List() = default;

    List(const List &other)
    {
        List copy;
        for (auto item = other.first(); item; item = item->next())
            copy.insert_after(copy.last(), item->data());
        swap(copy);
    }

    List(List &&other) noexcept
    {
        swap(other);
    }

    List &operator=(List other)
    {
        swap(other);
        return *this;
    }

    ~List()
    {
        while (head)
            erase_first();
    }

    Item *first() { return head; }
    const Item *first() const { return head; }
    Item *last() { return tail; }

    Item *insert(const Data &data)
    {
        return insert_after(nullptr, data);
    }

    Item *insert_after(Item *item, const Data &data)
    {
        Item *after = item ? item->next_item : head;
        Item *added = new Item(data, item, after);

        if (item)
            item->next_item = added;
        else
            head = added;

        if (after)
            after->previous = added;
        else
            tail = added;

        return added;
    }

    Item *erase_first()
    {
        return erase_next(nullptr);
    }

    Item *erase_next(Item *item)
    {
        Item *removed = item ? item->next_item : head;
        if (!removed)
            return nullptr;

        Item *after = removed->next_item;
        if (item)
            item->next_item = after;
        else
            head = after;

        if (after)
            after->previous = item;
        else
            tail = item;

        delete removed;
        return after;
    }

private:
    Item *head = nullptr;
    Item *tail = nullptr;

    void swap(List &other) noexcept
    {
        std::swap(head, other.head);
        std::swap(tail, other.tail);
    }
};

#endif
