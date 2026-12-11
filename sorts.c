#include "stack.h"
#include "sorts.h"
#include <stddef.h>
#include <string.h>

void normalize_word(char *word) {
    const char *from = "абвгдеёжзийклмнопрстуфхцчшщъыьэюяЁ";
    const char *to   = "АБВГДЕЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯЕ";

    for (int i = 0; from[i]; i += 2) {
        char letter[] = {from[i], from[i + 1], '\0'};
        char *match = strstr(word, letter);

        while (match) {
            match[0] = to[i];
            match[1] = to[i + 1];
            match = strstr(match + 2, letter);
        }
    }
}

int compare_words(const char *left, const char *right) {
    char a[64], b[64];
    strcpy(a, left);
    strcpy(b, right);
    normalize_word(a);
    normalize_word(b);
    return strcmp(a, b);
}

int compare_values(const Value *left, const Value *right, int students_mode) {
    if (students_mode) {
        int order = compare_words(left->student.surname, right->student.surname);
        if (order != 0) {
            return order;
        }
        return compare_words(left->student.name, right->student.name);
    }

    if (left->number < right->number) {
        return -1;
    }
    if (left->number > right->number) {
        return 1;
    }
    return 0;
}

void stack_insertion_sort(Stack *stack, int students_mode) {
    Stack sorted;
    stack_init(&sorted);
    while (!stack_is_empty(stack)) {
        Node *node = stack->top;
        stack->top = node->next;
        stack->size -= 1;

        while (!stack_is_empty(&sorted) &&
               compare_values(&sorted.top->value, &node->value, students_mode) > 0) {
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

Node *split_list(Node *head, int left_size) {
    Node *right_piece;
    Node *left_tail = head;

    for (int i = 1; i < left_size; i++) {
        left_tail = left_tail->next;
    }

    right_piece = left_tail->next;
    left_tail->next = NULL;
    return right_piece;
}

Node *merge_lists(Node *left, Node *right, int students_mode) {
    Node dummy = {0};
    Node *tail = &dummy;

    while (left != NULL && right != NULL) {
        if (compare_values(&left->value, &right->value, students_mode) <= 0) {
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

Node *merge_sort_list(Node *head, int size, int students_mode) {
    if (size <= 1) {
        return head;
    }

    int left_size = size / 2;
    int right_size = size - left_size;
    Node *right_head = split_list(head, left_size);

    Node *left = merge_sort_list(head, left_size, students_mode);
    Node *right = merge_sort_list(right_head, right_size, students_mode);

    return merge_lists(left, right, students_mode);
}

void stack_merge_sort(Stack *stack, int students_mode) {
    stack->top = merge_sort_list(stack->top, stack->size, students_mode);
}