#ifndef SORT_H
#define SORT_H

#include <stddef.h>

int is_sorted(const int *arr, size_t n);
void copy_array(const int *src, int *dst, size_t n);

void bubble_sort(int *arr, size_t n);
void selection_sort(int *arr, size_t n);
void insertion_sort(int *arr, size_t n);

#endif
