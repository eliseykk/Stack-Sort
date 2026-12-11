#ifndef STACK_H
#define STACK_H

enum {
    STACK_OK,
    STACK_ERR_EMPTY,
    STACK_ERR_MEMORY
};

typedef struct Student {
    char name[64];
    char surname[64];
} Student;

typedef union Value {
    int number;
    Student student;
} Value;

typedef struct Node {
    Value value;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    int size;
} Stack;


void stack_init(Stack *stack);
int stack_is_empty(const Stack *stack);
int stack_push(Stack *stack, Value value);
int stack_pop(Stack *stack, Value *out_value);
int stack_peek(const Stack *stack, Value *out_value);
void stack_free(Stack *stack);
int stack_move_top(Stack *from, Stack *to);

#endif