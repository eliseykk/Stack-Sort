#include "stack.h"
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>

void stack_init(Stack *stack) {
    stack->top = NULL;
    stack->size = 0;
}

int stack_is_empty(const Stack *stack) {
    return stack->top == NULL;
}

int stack_push(Stack *stack, Value value) {
    if (stack->size == INT_MAX) {
        return STACK_ERR_MEMORY;
    }

    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return STACK_ERR_MEMORY;
    }

    node->value = value;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return STACK_OK;
}

int stack_pop(Stack *stack, Value *out_value) {
    if (stack_is_empty(stack)) {
        return STACK_ERR_EMPTY;
    }

    Node *node = stack->top;
    Value value = node->value;
    stack->top = node->next;
    free(node);
    stack->size -= 1;
    *out_value = value;

    return STACK_OK;
}

int stack_peek(const Stack *stack, Value *out_value) {
        if (stack_is_empty(stack)) {
        return STACK_ERR_EMPTY;
    }

    *out_value = stack->top->value;
    return STACK_OK;
}

void stack_free(Stack *stack) {
    Value temp;
    while (!stack_is_empty(stack)) {
        stack_pop(stack, &temp);
    }
}

int stack_move_top(Stack *from, Stack *to) {
    if (stack_is_empty(from)) {
        return STACK_ERR_EMPTY;
    }
    Node *node = from->top;
    from->top = node->next;
    node->next = to->top;
    to->top = node;
    to->size += 1;
    from->size -= 1;
    return STACK_OK;
}