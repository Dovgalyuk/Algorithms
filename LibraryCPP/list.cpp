#include "list.h"

struct ListItem
{
    Data data;
    ListItem *next;
};

struct List
{
    ListItem *first;
    ListItem *last;
};

List *list_create()
{
    return new List{nullptr, nullptr};
}

void list_delete(List *list)
{
    if (!list)
        return;
    while (list->first)
        list_erase_first(list);
    delete list;
}

ListItem *list_first(List *list)
{
    return list->first;
}

ListItem *list_last(List *list)
{
    return list->last;
}

Data list_item_data(const ListItem *item)
{
    return item->data;
}

ListItem *list_item_next(ListItem *item)
{
    return item->next;
}

ListItem *list_item_prev(ListItem *)
{
    return nullptr;
}

ListItem *list_insert(List *list, Data data)
{
    return list_insert_after(list, nullptr, data);
}

ListItem *list_insert_after(List *list, ListItem *item, Data data)
{
    ListItem *&next = item ? item->next : list->first;
    next = new ListItem{data, next};
    if (!next->next)
        list->last = next;
    return next;
}

ListItem *list_erase_first(List *list)
{
    return list_erase_next(list, nullptr);
}

ListItem *list_erase_next(List *list, ListItem *item)
{
    ListItem *&next = item ? item->next : list->first;
    if (next)
    {
        ListItem *removed = next;
        next = removed->next;
        if (!next)
            list->last = item;
        delete removed;
    }
    return next;
}
