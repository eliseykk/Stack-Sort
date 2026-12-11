#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "stack.h"

enum {
    INPUT_OK, INPUT_EOF, INPUT_INVALID, INPUT_RANGE, INPUT_MEMORY, INPUT_IO
};

int read_line(FILE *stream, char **line);
int parse_stack(const char *line, Stack *stack);
int parse_students(char *line, Stack *stack);
const char *input_error(int status);

#endif
