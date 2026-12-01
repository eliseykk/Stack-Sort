#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <windows.h>
#include "stack.h"
#include "sorts.h"
int main() {

Stack merge;
Stack insertion;

stack_init(&merge);
stack_init(&insertion);

srand(42);

for (int i = 0; i < 5000; i++) {
    int value = rand();
    stack_push(&insertion, value);
    stack_push(&merge, value);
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

printf("Прямым включением: %.3f мс\nСлиянием: %.3f мс\n",
       insertion_ms, merge_ms);
}