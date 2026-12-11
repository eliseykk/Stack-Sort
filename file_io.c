#include <stdio.h>
#include "file_io.h"




int print_saved_result(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return 1;
    }

    char buffer[256];
    int output_failed = 0;

    while (fgets(buffer, sizeof buffer, file) != NULL) {
        if (fputs(buffer, stdout) == EOF) {
            output_failed = 1;
            break;
        }
    }

    int read_failed = ferror(file);
    int close_result = fclose(file);

    if (read_failed || output_failed || close_result == EOF) {
        puts("Не удалось полностью вывести содержимое файла.");
        return 1;
    }

    return 0;
}

int write_sorted_row(FILE *stream, const Stack *sorted, int students_mode) {
    for (const Node *node = sorted->top; node; node = node->next) {
        char separator = node->next ? ' ' : '\n';
        int written;
        if (students_mode) {
            written = fprintf(stream, "%s %s%c",
                              node->value.student.surname,
                              node->value.student.name, separator);
        } else {
            written = fprintf(stream, "%d%c", node->value.number, separator);
        }
        if (written < 0) {
            return 1;
        }
    }
    return 0;
}

int save_result(const char *filename, const char *line,
                const Stack *sorted, int students_mode) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 1;
    }

    int failed = fputs(line, file) == EOF || fputc('\n', file) == EOF ||
                 write_sorted_row(file, sorted, students_mode);
    int close_result = fclose(file);
    return failed || close_result == EOF;
}
