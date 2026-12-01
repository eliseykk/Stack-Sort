#include "stack.h"
#include "sorts.h"
#include <stddef.h>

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

static Node *split_list(Node *head, int left_size) {
    Node *right_piece;
    Node *left_tail = head;

    for (int i = 1; i < left_size; i++) {
        left_tail = left_tail->next;
    }

    right_piece = left_tail->next;
    left_tail->next = NULL;
    return right_piece;
}

static Node *merge_lists(Node *left, Node *right) {
    Node dummy = {0};
    Node *tail = &dummy;

    while (left != NULL && right != NULL) {
        if (left->value <= right->value) {
            tail->next = left;
            left = left->next;
        } else {
            tail->next = right;
            right = right->next;
        }

        tail = tail->next;
    }

    tail->next = left != NULL ? left : right;
    return dummy.next;
}

static Node *merge_sort_list(Node *head, int size) {
    if (size <= 1) {
        return head;
    }

    int left_size = size / 2;
    int right_size = size - left_size;
    Node *right_head = split_list(head, left_size);

    Node *left = merge_sort_list(head, left_size);
    Node *right = merge_sort_list(right_head, right_size);

    return merge_lists(left, right);
}

void stack_merge_sort(Stack *stack) {
    stack->top = merge_sort_list(stack->top, stack->size);
}