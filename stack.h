#ifndef STACK_H
#define STACK_H

enum {
    STACK_OK,
    STACK_ERR_EMPTY,
    STACK_ERR_MEMORY
};

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    int size;
} Stack;


void stack_init(Stack *stack);
int stack_is_empty(const Stack *stack);
int stack_push(Stack *stack, int value);
int stack_pop(Stack *stack, int *out_value);
int stack_peek(const Stack *stack, int *out_value);
void stack_free(Stack *stack);
int stack_move_top(Stack *from, Stack *to);

#endif