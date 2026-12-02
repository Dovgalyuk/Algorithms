#include "stack.h"
#include "list.h"
#include <stdexcept>

struct Stack
{
    List *items = list_create();
};

Stack *stack_create()
{
    return new Stack;
}

void stack_delete(Stack *stack)
{
    if (!stack)
        return;
    list_delete(stack->items);
    delete stack;
}

void stack_push(Stack *stack, Data data)
{
    list_insert(stack->items, data);
}

Data stack_get(const Stack *stack)
{
    const ListItem *top = list_first(stack->items);
    if (!top)
        throw std::underflow_error("Stack underflow");
    return list_item_data(top);
}

void stack_pop(Stack *stack)
{
    list_erase_first(stack->items);
}

bool stack_empty(const Stack *stack)
{
    return list_first(stack->items) == nullptr;
}
