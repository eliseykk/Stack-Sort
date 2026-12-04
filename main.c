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
    if (argc != 1) {
        puts("Использование: lab3 [--file имя_файла]");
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
        status = parse_stack(line, &stack);
        if (status != INPUT_OK) {
            puts(input_error(status));
            stack_free(&stack);
            free(line);
            return 1;
        }

        stack_insertion_sort(&stack);
        int failed = save_result("result.txt", line, &stack);
        stack_free(&stack);
        free(line);
        if (failed) {
            puts("Не удалось сохранить result.txt.");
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
