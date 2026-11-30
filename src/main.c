#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

typedef void (*sort_fn)(int *, size_t);

static void run_case(const char *algo_name, sort_fn fn, const int *base, size_t n) {
    int *copy = NULL;
    if (n > 0) {
        copy = malloc(n * sizeof(int));
        if (copy == NULL) {
            fprintf(stderr, "Falha de memoria\n");
            exit(EXIT_FAILURE);
        }
        copy_array(base, copy, n);
    }

    fn(copy, n);
    int ok = is_sorted(copy, n);
    printf("[%s] tamanho %zu -> %s\n", algo_name, n, ok ? "OK" : "FALHOU");

    free(copy);
}

int main(void) {
    int case1[] = {38, 27, 43, 3, 9, 82, 10};
    int case2[] = {1, 2, 3, 4, 5, 6};
    int case3[] = {5, 1, 5, 2, 5, 0, 2};
    int case4[] = {42};

    sort_fn algos[] = {bubble_sort, selection_sort, insertion_sort};
    const char *names[] = {"bubble_sort", "selection_sort", "insertion_sort"};

    for (size_t i = 0; i < 3; i++) {
        run_case(names[i], algos[i], case1, sizeof(case1) / sizeof(case1[0]));
        run_case(names[i], algos[i], case2, sizeof(case2) / sizeof(case2[0]));
        run_case(names[i], algos[i], case3, sizeof(case3) / sizeof(case3[0]));
        run_case(names[i], algos[i], case4, sizeof(case4) / sizeof(case4[0]));
        run_case(names[i], algos[i], NULL, 0);
    }

    return 0;
}