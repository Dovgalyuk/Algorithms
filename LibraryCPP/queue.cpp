#include "queue.h"
#include "list.h"

struct Queue
{
    List *list;
};

// Создание пустой очереди
Queue *queue_create()
{
    Queue *queue = new Queue;
    queue->list = list_create();

    return queue;
}

// Удаление очереди
void queue_delete(Queue *queue)
{
    list_delete(queue->list);
    delete queue;
}

// Добавление элемента в конец очереди
void queue_insert(Queue *queue, Data data)
{
    list_insert_after(queue->list,
                      list_last(queue->list),
                      data);
}

// Получение первого элемента
Data queue_get(const Queue *queue)
{
    return list_item_data(list_first(queue->list));
}

// Удаление первого элемента
void queue_remove(Queue *queue)
{
    list_erase_first(queue->list);
}

// Проверка очереди на пустоту
bool queue_empty(const Queue *queue)
{
    return list_first(queue->list) == nullptr;
}