#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "input.h"
#include "sorts.h"

int main(int argc, char *argv[]) {
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return print_saved_result(argv[2]);
    }
    int students_mode = argc == 2 && strcmp(argv[1], "--students") == 0;
    if (argc != 1 && !students_mode) {
        puts("Использование: lab3 [--students | --file имя_файла]");
        return 1;
    }

    for (;;) {
        char *line = NULL;
        int status = read_line(stdin, &line);
        if (status == INPUT_EOF) {
            return 0;
        }
        if (status != INPUT_OK) {
            puts(input_error(status));
            return 1;
        }

        Stack stack;
        stack_init(&stack);
        if (students_mode) {
            char *copy = malloc(strlen(line) + 1);
            if (copy == NULL) {
                status = INPUT_MEMORY;
            } else {
                strcpy(copy, line);
                status = parse_students(copy, &stack);
                free(copy);
            }
        } else {
            status = parse_stack(line, &stack);
        }
        if (status != INPUT_OK) {
            if (students_mode && status == INPUT_INVALID) {
                puts("Ожидались пары «Фамилия Имя».");
            } else if (students_mode && status == INPUT_RANGE) {
                puts("Фамилия или имя занимает больше 63 байтов.");
            } else {
                puts(input_error(status));
            }
            stack_free(&stack);
            free(line);
            return 1;
        }

        stack_insertion_sort(&stack, students_mode);
        int failed = save_result("result.txt", line, &stack, students_mode);
        if (failed) {
            puts("Не удалось сохранить result.txt.");
        } else {
            failed = write_sorted_row(stdout, &stack, students_mode);
        }
        stack_free(&stack);
        free(line);
        if (failed) {
            return 1;
        }

        puts("Повторить? [y/N]");
        char *answer = NULL;
        status = read_line(stdin, &answer);
        if (status == INPUT_EOF) {
            return 0;
        }
        if (status != INPUT_OK) {
            puts(input_error(status));
            return 1;
        }
        int repeat = strcmp(answer, "y") == 0 || strcmp(answer, "Y") == 0;
        free(answer);
        if (!repeat) {
            return 0;
        }
    }
}
