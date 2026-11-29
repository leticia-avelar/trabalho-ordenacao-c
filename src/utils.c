#include "sort.h"

int is_sorted(const int *arr, size_t n) {
    if (arr == NULL || n <= 1) {
        return 1;
    }
    for (size_t i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return 0;
        }
    }
    return 1;
}

void copy_array(const int *src, int *dst, size_t n) {
    if (src == NULL || dst == NULL) {
        return;
    }
    for (size_t i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}