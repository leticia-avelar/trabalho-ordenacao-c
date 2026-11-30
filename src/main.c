#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sort.h"

typedef void (*sort_fn)(int *, size_t);

static void fill_random(int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
}

static void fill_sorted(int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)i;
    }
}

static void fill_reverse(int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        arr[i] = (int)(n - i);
    }
}

static double measure_time_ms(sort_fn fn, const int *base, int *work, size_t n) {
    copy_array(base, work, n);
    clock_t start = clock();
    fn(work, n);
    clock_t end = clock();

    if (!is_sorted(work, n)) {
        fprintf(stderr, "Erro: vetor nao foi ordenado corretamente!\n");
        exit(EXIT_FAILURE);
    }

    return ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

static void run_scenario(const char *scenario_name, void (*fill_fn)(int *, size_t), size_t n) {
    int *base = malloc(n * sizeof(int));
    int *work = malloc(n * sizeof(int));

    if (!base || !work) {
        fprintf(stderr, "Erro ao alocar memoria.\n");
        free(base);
        free(work);
        exit(EXIT_FAILURE);
    }

    fill_fn(base, n);

    double t_bubble = measure_time_ms(bubble_sort, base, work, n);
    double t_selection = measure_time_ms(selection_sort, base, work, n);
    double t_insertion = measure_time_ms(insertion_sort, base, work, n);

    printf("| %-10s | %7zu | %11.2f ms | %14.2f ms | %14.2f ms |\n",
           scenario_name, n, t_bubble, t_selection, t_insertion);

    free(base);
    free(work);
}

int main(void) {
    srand(42);

    size_t sizes[] = {1000, 10000, 30000};
    size_t num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("=== BENCHMARK DE ALGORITMOS DE ORDENACAO ===\n\n");
    printf("| Cenario    | Tamanho | Bubble Sort    | Selection Sort    | Insertion Sort    |\n");
    printf("|------------|---------|----------------|-------------------|-------------------|\n");

    for (size_t i = 0; i < num_sizes; i++) {
        run_scenario("Aleatorio", fill_random, sizes[i]);
        run_scenario("Ordenado", fill_sorted, sizes[i]);
        run_scenario("Inverso", fill_reverse, sizes[i]);
        printf("|------------|---------|----------------|-------------------|-------------------|\n");
    }

    return 0;
}