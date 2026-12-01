#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include "sorts.h"
#include "stack.h"
#include "file_io.h"

int run_once() {
     char line[256];
    if (!fgets(line, sizeof line, stdin)) {
        return 1;
    }

    Stack stack;
    stack_init(&stack);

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
            printf("Допустимый диапазон: от %d до %d.\n", INT_MIN, INT_MAX);  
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


    stack_insertion_sort(&stack);

    file = fopen("result.txt", "a");
    if (file == NULL) {
        puts("Не удалось открыть result.txt.");
        stack_free(&stack);
        return 1;
    }

    int value;
    while (stack_pop(&stack, &value) == STACK_OK) {
        char separator = stack_is_empty(&stack) ? '\n' : ' ';

        if (fprintf(file, "%d%c", value, separator) < 0) {
            puts("Не удалось сохранить отсортированный ряд.");
            fclose(file);
            stack_free(&stack);
            return 1;
        }
    }

    if (fclose(file) == EOF) {
        puts("Не удалось закрыть result.txt после записи.");
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return print_saved_result(argv[2]);
    }

    if (argc != 1) {
        puts("Использование: lab3.exe [--file имя_файла]");
        return 1;
    }

    while(1) {
        int status = run_once();
        if (status != 0) {
            return status;
        }

        char answer[16];
        puts("Повторить? [y/N]");

        if (fgets(answer, sizeof answer, stdin) == NULL ||
            (answer[0] != 'y' && answer[0] != 'Y')) {
            return 0;
        }
    }
}