#include "list.h"

struct ListItem
{
    Data data;
    ListItem *next;
    ListItem *prev;
    bool dummy;
};

struct List
{
    ListItem head;
};

// Создание пустого списка
List *list_create()
{
    List *list = new List;

    list->head.data = 0;
    list->head.next = &list->head;
    list->head.prev = &list->head;
    list->head.dummy = true;

    return list;
}

// Удаление списка
void list_delete(List *list)
{
    while (list_first(list) != nullptr)
    {
        list_erase_first(list);
    }

    delete list;
}

// Получение первого элемента
ListItem *list_first(List *list)
{
    if (list->head.next == &list->head)
        return nullptr;

    return list->head.next;
}

// Получение последнего элемента
ListItem *list_last(List *list)
{
    if (list->head.prev == &list->head)
        return nullptr;

    return list->head.prev;
}

// Получение данных элемента
Data list_item_data(const ListItem *item)
{
    return item->data;
}

// Получение следующего элемента
ListItem *list_item_next(ListItem *item)
{
    if (item == nullptr || item->next->dummy)
        return nullptr;

    return item->next;
}

// Получение предыдущего элемента
ListItem *list_item_prev(ListItem *item)
{
    if (item == nullptr || item->prev->dummy)
        return nullptr;

    return item->prev;
}

// Добавление элемента в начало
ListItem *list_insert(List *list, Data data)
{
    return list_insert_after(list, nullptr, data);
}

// Добавление элемента после указанного
ListItem *list_insert_after(List *list,
                           ListItem *item,
                           Data data)
{
    if (item == nullptr)
        item = &list->head;

    ListItem *newItem = new ListItem;

    newItem->data = data;
    newItem->dummy = false;

    newItem->next = item->next;
    newItem->prev = item;

    item->next->prev = newItem;
    item->next = newItem;

    return newItem;
}

// Удаление первого элемента
ListItem *list_erase_first(List *list)
{
    return list_erase_next(list, nullptr);
}

// Удаление элемента после указанного
ListItem *list_erase_next(List *list, ListItem *item)
{
    if (item == nullptr)
        item = &list->head;

    ListItem *removed = item->next;

    if (removed == &list->head)
        return nullptr;

    ListItem *next = removed->next;

    item->next = next;
    next->prev = item;

    delete removed;

    if (next == &list->head)
        return nullptr;

    return next;
}