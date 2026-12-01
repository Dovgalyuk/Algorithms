#ifndef LIST_TEMPLATE_H
#define LIST_TEMPLATE_H

template <typename Data> class List
{
public:
    class Item
    {
    private:
        Item* nextItem = nullptr;
        Item* prevItem = nullptr;
        Data value{};
        bool dummy = false;

        friend class List<Data>;
    public:
        Item *next() {
            if (nextItem == nullptr || nextItem->dummy) {
                return nullptr;
            }
            return nextItem;
        }
        Item *prev() {
            if (prevItem == nullptr || prevItem->dummy) {
                return nullptr;
            }
            return prevItem;
        }
        Data data() const { return value; }

        Data& data_ref() {
            return value;
        }

        const Data& data_ref() const {
            return value;
        }
    };

    // Creates new list
    List()
    {
        head = new Item;

        head->dummy = true;
        head->nextItem = head;
        head->prevItem = head;
    }

    // copy constructor
    List(const List &a) : List()
    {
        for (Item* item = a.head; item != a.head; item = item->nextItem) {
            insert_after(last(), item->value);
        }
    }

    // assignment operator
    List &operator=(const List &a)
    {
        if (this == &a) return *this;

        while (first() != nullptr) erase_first();

        for (Item* item = a.head->nextItem; item != a.head; item = item->nextItem) {
            insert_after(last(), item->value);
        }

        return *this;
    }

    // Destroys the list and frees the memory
    ~List()
    {
        while (first() != nullptr) {
            erase_first();
        }
        delete head;
    }

    // Retrieves the first item from the list
    Item *first()
    {
        return head->next();
    }

    // Retrieves the last item of the list
    Item *last()
    {
        return head->prev();
    }

    // Inserts new list item into the beginning
    Item *insert(Data data)
    {
        return insert_after(head, data);
    }

    // Inserts new list item after the specified item
    // Inserts first element if item is null
    Item *insert_after(Item *item, Data data)
    {
        if (item == nullptr) item = head;

        Item* newItem = new Item;

        newItem->value = data;

        newItem->nextItem = item->nextItem;
        newItem->prevItem = item;

        item->nextItem->prevItem = newItem;
        item->nextItem = newItem;

        return newItem;
    }

    // Deletes the first list item.
    // Returns pointer to the item next to the deleted one.
    Item *erase_first()
    {
        return erase_next(head);
    }

    // Deletes the list item following the specified one.
    // Deletes the first element when item is null.
    // Returns pointer to the item next to the deleted one.
    // Should be O(1)
    Item *erase_next(Item *item)
    {
        if (item == nullptr) item = head;

        Item* delItem = item->nextItem;

        if (delItem == head) return nullptr;

        item->nextItem = delItem->nextItem;
        delItem->nextItem->prevItem = item;

        delete delItem;

        return item->next();
    }
private:
    Item* head;
};

#endif
