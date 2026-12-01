#ifndef LIST_TEMPLATE_H
#define LIST_TEMPLATE_H

template <typename Data> class List
{
public:
    class Item
    {
    public:
        Item *next() {
            if (nextItem->isDummy) {
                return nullptr;
            }

            return nextItem;
        }
        
        Item *prev() { return nullptr; }

        Data data() const {
            return value;
        }

        Data& data() {
            return value;
        }
    private:
        Data value;
        Item* nextItem;
        bool isDummy;

        friend class List;

        Item(Data data, Item* next, bool isDum = false) {
            value = data;
            nextItem = next;
            isDummy = isDum;
        }
    };

    List()
    {
        head = new Item(Data(), nullptr, true);
        head->nextItem = head;
        tail = nullptr;
    }

    // copy constructor
    List(const List &a) : List()
    {
        Item* current = a.head->nextItem;

        while (current != a.head) {
            insert_after(tail, current->value);
            current = current->nextItem;
        }
    }

    // assignment operator
    List &operator=(const List &a)
    {
        if (this == &a) {
            return *this;
        }

        while (first() != nullptr) {
            erase_first();
        }

        Item* current = a.head->nextItem;

        while (current != a.head) {
            insert_after(tail, current->value);
            current = current->nextItem;
        }

        return *this;
    }

    // Destroys the list and frees the memory
    ~List()
    {
        Item* current = head->nextItem;

        while (current != head) {
            Item* temp = current;
            current = current->nextItem;
            delete temp;
        }

        delete head;
    }

    // Retrieves the first item from the list
    Item *first()
    {
        if (head->nextItem != head) {
            return head->nextItem;
        }
        return nullptr;
    }

    // Retrieves the last item of the list
    Item *last()
    {
        return tail;
    }

    // Inserts new list item into the beginning
    Item *insert(Data data)
    {
        Item* newItem = new Item(data, head->nextItem);
        head->nextItem = newItem;

        if (tail == nullptr) {
            tail = newItem;
        }

        return newItem;
    }

    // Inserts new list item after the specified item
    // Inserts first element if item is null
    Item *insert_after(Item *item, Data data)
    {
        if (item == nullptr) {
            return insert(data);
        }

        Item* newItem = new Item(data, item->nextItem);
        item->nextItem = newItem;

        if (item == tail) {
            tail = newItem;
        }

        return newItem;
    }

    // Deletes the first list item.
    // Returns pointer to the item next to the deleted one.
    Item *erase_first()
    {
        if (head->nextItem == head) {
            return nullptr;
        }

        Item* removed = head->nextItem;
        head->nextItem = removed->nextItem;

        if (removed == tail) {
            tail = nullptr;
        }

        delete removed;

        return first();
    }

    // Deletes the list item following the specified one.
    // Deletes the first element when item is null.
    // Returns pointer to the item next to the deleted one.
    // Should be O(1)
    Item *erase_next(Item *item)
    {
        if (item == nullptr) {
           return erase_first();
        }

        if (item->nextItem == head) {
            return nullptr;
        }

        Item* removed = item->nextItem;
        item->nextItem = removed->nextItem;

        if (removed == tail) {
            tail = item;
        }

        delete removed;

        return item->next();
    }
private:
    Item* head;
    Item* tail;
};

#endif
