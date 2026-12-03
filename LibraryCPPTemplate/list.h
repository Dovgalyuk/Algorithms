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
        Data data() const { return data_; }
        void setData(const Data &data) { data_ = data; }

    private:
        friend class List<Data>;
        Item(const Data &data, Item *prev = nullptr, Item *next = nullptr)
            : data_(data), prev_(prev), next_(next)
        {
        }

        Data data_;
        Item *prev_;
        Item *next_;
    };

    // создаёт новый список
    List() : head_(nullptr), tail_(nullptr)
    {
    }

    // конструктор копирования
    List(const List &a) : head_(nullptr), tail_(nullptr)
    {
        copyFrom(a);
    }

    // оператор присваивания
    List &operator=(const List &a)
    {
        if (this != &a)
        {
            clear();
            copyFrom(a);
        }
        return *this;
    }

    // уничтожает список и освобождает память
    ~List()
    {
        clear();
    }

    // возвращает первый элемент списка
    Item *first()
    {
        return head_;
    }

    const Item *first() const
    {
        return head_;
    }

    // возвращает последний элемент списка
    Item *last()
    {
        return tail_;
    }

    const Item *last() const
    {
        return tail_;
    }

    // вставляет новый элемент в начало списка
    Item *insert(Data data)
    {
        Item *item = new Item(data, nullptr, head_);
        if (head_)
        {
            head_->prev_ = item;
        }
        else
        {
            tail_ = item;
        }
        head_ = item;
        return item;
    }

    // вставляет новый элемент после указанного
    // вставляет в начало, если item равен null
    Item *insert_after(Item *item, Data data)
    {
        if (!item)
        {
            return insert(data);
        }
        Item *newItem = new Item(data, item, item->next_);
        if (item->next_)
        {
            item->next_->prev_ = newItem;
        }
        else
        {
            tail_ = newItem;
        }
        item->next_ = newItem;
        return newItem;
    }

    // удаляет первый элемент списка
    // возвращает указатель на элемент, следующий за удалённым
    Item *erase_first()
    {
        if (!head_)
        {
            return nullptr;
        }
        Item *next = head_->next_;
        delete head_;
        head_ = next;
        if (head_)
        {
            head_->prev_ = nullptr;
        }
        else
        {
            tail_ = nullptr;
        }
        return head_;
    }

    // удаляет элемент списка, следующий за указанным
    // удаляет первый элемент, если item равен null
    // возвращает указатель на элемент, следующий за удалённым
    // должен работать за O(1)
    Item *erase_next(Item *item)
    {
        if (!item)
        {
            return erase_first();
        }
        Item *toDelete = item->next_;
        if (!toDelete)
        {
            return nullptr;
        }
        Item *after = toDelete->next_;
        item->next_ = after;
        if (after)
        {
            after->prev_ = item;
        }
        else
        {
            tail_ = item;
        }
        delete toDelete;
        return after;
    }

private:
    void clear()
    {
        while (head_)
        {
            erase_first();
        }
    }

    void copyFrom(const List &a)
    {
        Item *lastInserted = nullptr;
        for (const Item *cur = a.head_; cur != nullptr; cur = cur->next_)
        {
            lastInserted = insert_after(lastInserted, cur->data_);
        }
    }

    Item *head_;
    Item *tail_;
};

#endif
