#ifndef FILE_IO_H
#define FILE_IO_H

#include "stack.h"

int print_saved_result(const char *filename);
int save_result(const char *filename, const char *line, const Stack *sorted);

#endif
