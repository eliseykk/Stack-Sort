#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include "stack.h"

int main(void) {
    char line[256];
    if (!fgets(line, sizeof line, stdin)) {
        return 1;
    }

    Stack stack;

    char *p = line;

    while (1) {
        while (isspace((unsigned char)*p)) {
            p++;
        }

        if (*p == '\0') {
            break;
        }

        char *end;
        errno = 0;
        long number = strtol(p, &end, 10);

        if (end == p || (*end != '\0' && !isspace((unsigned char)*end))) {
            puts("Ожидалось целое число.");
            stack_free(&stack);
            return 1;
        }

        if (errno == ERANGE || number < INT_MIN || number > INT_MAX) {
            puts("Слишком большое число.");
            stack_free(&stack);
            return 1;
        }

        stack_push(&stack, (int)number);
        p = end;
    }

    FILE *file = fopen("result.txt", "w");

    if (file == NULL) {
        puts("Не удалось открыть result.txt.");
        stack_free(&stack);
        return 1;
    }

    int write_result = fputs(line, file);
    int close_result = fclose(file);

    if (write_result == EOF || close_result == EOF) {
        puts("Не удалось сохранить исходный ряд.");
        stack_free(&stack);
        return 1;
    }

}