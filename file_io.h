#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdio.h>
#include "stack.h"

int print_saved_result(const char *filename);
int write_sorted_row(FILE *stream, const Stack *sorted, int students_mode);
int save_result(const char *filename, const char *line,
                const Stack *sorted, int students_mode);

#endif
