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
