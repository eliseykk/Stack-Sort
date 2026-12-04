#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "input.h"
#include "sorts.h"

int benchmark_file(int count) {
    char filename[64];
    snprintf(filename, sizeof filename, "test_data/input_%d.txt", count);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        return 1;
    }

    char *line = NULL;
    int status = read_line(file, &line);
    fclose(file);

    if (status != INPUT_OK) {
        fprintf(stderr, "Не удалось прочитать %s.\n", filename);
        return 1;
    }

    Stack insertion;
    Stack merge;
    stack_init(&insertion);
    stack_init(&merge);

    int loaded = parse_stack(line, &insertion) == INPUT_OK &&
                 parse_stack(line, &merge) == INPUT_OK &&
                 insertion.size == count && merge.size == count;
    free(line);

    if (!loaded) {
        fprintf(stderr, "Ошибка загрузки чисел из %s.\n", filename);
        stack_free(&insertion);
        stack_free(&merge);
        return 1;
    }

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);

    QueryPerformanceCounter(&start);
    stack_insertion_sort(&insertion);
    QueryPerformanceCounter(&end);
    double insertion_ms = 1000.0 * (end.QuadPart - start.QuadPart)
                        / frequency.QuadPart;

    QueryPerformanceCounter(&start);
    stack_merge_sort(&merge);
    QueryPerformanceCounter(&end);
    double merge_ms = 1000.0 * (end.QuadPart - start.QuadPart)
                    / frequency.QuadPart;

    printf("%d | %.3f | %.3f\n", count, insertion_ms, merge_ms);

    stack_free(&insertion);
    stack_free(&merge);
    return 0;
}

int main(void) {
    const int sizes[] = {1000, 2000, 4000, 8000, 16000, 32000};

    puts("n | прямое включение(мс) | слияние(мс)");

    for (size_t i = 0; i < sizeof sizes / sizeof sizes[0]; i++) {
        if (benchmark_file(sizes[i]) != 0) {
            return 1;
        }
    }

    return 0;
}