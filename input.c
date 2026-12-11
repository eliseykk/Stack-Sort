#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int read_line(FILE *stream, char **line) {
    size_t size = 0;
    size_t capacity = 256;
    int c;
    char *buffer = malloc(capacity);
    if (!buffer) {
        return INPUT_MEMORY;
    }

    while ((c = fgetc(stream)) != EOF && c != '\n') {
        if (c == '\0') {
            free(buffer);
            return INPUT_INVALID;
        }
        if (size == capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                free(buffer);
                return INPUT_MEMORY;
            }
            capacity *= 2;
            char *expanded = realloc(buffer, capacity);
            if (!expanded) {
                free(buffer);
                return INPUT_MEMORY;
            }
            buffer = expanded;
        }
        buffer[size++] = (char)c;
    }

    if (c == EOF && (ferror(stream) || size == 0)) {
        free(buffer);
        return ferror(stream) ? INPUT_IO : INPUT_EOF;
    }

    if (size > 0 && buffer[size - 1] == '\r') {
        size--;
    }
    buffer[size] = '\0';
    *line = buffer;
    return INPUT_OK;
}

int parse_stack(const char *line, Stack *stack) {
    const char *p = line;
    while (*p) {
        while (isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }

        char *end;
        errno = 0;
        long value = strtol(p, &end, 10);
        if (end == p || (*end && !isspace((unsigned char)*end))) {
            return INPUT_INVALID;
        }
        if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            return INPUT_RANGE;
        }
        Value item;
        item.number = (int)value;
        if (stack_push(stack, item) != STACK_OK) {
            return INPUT_MEMORY;
        }
        p = end;
    }
    return stack_is_empty(stack) ? INPUT_INVALID : INPUT_OK;
}

int parse_students(char *line, Stack *stack) {
    const char *spaces = " \t\r\n\v\f";
    char *surname = strtok(line, spaces);

    if (surname == NULL) {
        return INPUT_INVALID;
    }

    while (surname != NULL) {
        char *name = strtok(NULL, spaces);
        if (name == NULL) {
            return INPUT_INVALID;
        }

        Value item = {0};

        if (strlen(surname) >= sizeof item.student.surname ||
            strlen(name) >= sizeof item.student.name) {
            return INPUT_RANGE;
        }

        strcpy(item.student.surname, surname);
        strcpy(item.student.name, name);

        if (stack_push(stack, item) != STACK_OK) {
            return INPUT_MEMORY;
        }

        surname = strtok(NULL, spaces);
    }

    return INPUT_OK;
}

const char *input_error(int status) {
    switch (status) {
        case INPUT_EOF: return "Пустой файл.";
        case INPUT_INVALID: return "Ожидался ряд целых чисел.";
        case INPUT_RANGE: return "Число вне диапазона int.";
        case INPUT_MEMORY: return "Недостаточно памяти для ряда.";
        default: return "Ошибка чтения.";
    }
}
