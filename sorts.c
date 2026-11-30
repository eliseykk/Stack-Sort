#include "stack.h"
#include "sorts.h"

void stack_insertion_sort(Stack *stack) {
    Stack sorted;
    stack_init(&sorted);
    while (!stack_is_empty(stack)) {
        Node *node = stack->top;
        stack->top = node->next;
        stack->size -= 1;

        while (!stack_is_empty(&sorted) && sorted.top->value > node->value) {
            stack_move_top(&sorted, stack);
        }
        node->next = sorted.top;
        sorted.top = node;
        sorted.size += 1;
    }
    while (!stack_is_empty(&sorted)) {
    stack_move_top(&sorted, stack);
    }
}