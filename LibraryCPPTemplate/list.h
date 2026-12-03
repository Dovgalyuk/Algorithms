#ifndef LIST_TEMPLATE_H
#define LIST_TEMPLATE_H

template <typename Data> class List
{
public:
    class Item
    {
    public:
        Item *next() { return next_; }
        const Item *next() const { return next_; }
        Item *prev() { return prev_; }
        const Item *prev() const { return prev_; }
        Data &data() { return data_; }
        const Data &data() const { return data_; }
    private:
        friend class List;

        Item(const Data &value) : data_(value), next_(nullptr), prev_(nullptr) {}

        Data data_;
        Item *next_;
        Item *prev_;
    };

    // Creates new list
    List() : head_(nullptr), tail_(nullptr) {}

    // copy constructor
    List(const List &other) : List()
    {
        for (Item *item = other.head_; item != nullptr; item = item->next()) 
            insert_after(last(), item->data());
    }

    // assignment operator
    List &operator=(const List &other)
    {
        if (this != &other) {
            while (head_ != nullptr) 
                erase_first();
            
            for (Item *item = other.head_; item != nullptr; item = item->next())
                insert_after(last(), item->data());
        }
        return *this;
    }

    // Destroys the list and frees the memory
    ~List()
    {
        while (head_ != nullptr) 
            erase_first();
    }

    // Retrieves the first item from the list
    Item *first()
    {
        return head_;
    }

    const Item *first() const
    {
        return head_;
    }

    // Retrieves the last item of the list
    Item *last()
    {
        return tail_;
    }

    const Item *last() const
    {
        return tail_;
    }

    // Inserts new list item into the beginning
    Item *insert(Data data)
    {
        return insert_after(nullptr, data);
    }

    // Inserts new list item after the specified item
    // Inserts first element if item is null
    Item *insert_after(Item *item, Data data)
    {
        Item *new_item = new Item(data);

        if (item == nullptr)  {
            new_item->next_ = head_;
            head_ = new_item;
        } else {
            new_item->prev_ = item;
            new_item->next_ = item->next_;
            item->next_ = new_item;
        }

        if (new_item->next_ == nullptr) {
            tail_ = new_item;
        } else {
            new_item->next_->prev_ = new_item;
        }
        return new_item;
    }

    // Deletes the first list item.
    // Returns pointer to the item next to the deleted one.
    Item *erase_first()
    {
        return erase_next(nullptr);
    }

    // Deletes the list item following the specified one.
    // Deletes the first element when item is null.
    // Returns pointer to the item next to the deleted one.
    // Should be O(1)
    Item *erase_next(Item *item)
    {
        Item *to_delete = (item == nullptr) ? head_ : item->next_;

        if (to_delete == nullptr) //if this the elemet to delete is after the last element in the list
            return nullptr;

        Item *next = to_delete->next_;
        if (item == nullptr) 
            head_ = next;
        else 
            item->next_ = next;

        if (next != nullptr) 
            next->prev_ = item;
        else
            tail_ = item;

        delete to_delete;
        return next;
    }
private:
    Item *head_;
    Item *tail_;
};

#endif
