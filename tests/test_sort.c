#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "sort.h"

typedef void (*sort_fn)(int *, size_t);

static void assert_sorted_equal(const int *actual, const int *expected, size_t n) {
    assert(is_sorted(actual, n) == 1);
    for (size_t i = 0; i < n; i++) {
        assert(actual[i] == expected[i]);
    }
}

static void test_utils(void) {
    int empty[] = {1};
    assert(is_sorted(NULL, 0) == 1);
    assert(is_sorted(empty, 0) == 1);
    assert(is_sorted(empty, 1) == 1);

    int sorted[] = {-5, 0, 2, 2, 9};
    int unsorted[] = {3, 1, 2};
    assert(is_sorted(sorted, 5) == 1);
    assert(is_sorted(unsorted, 3) == 0);

    int dst[3] = {0};
    copy_array(unsorted, dst, 3);
    for (size_t i = 0; i < 3; i++) {
        assert(dst[i] == unsorted[i]);
    }
}

static void test_algorithm(const char *name, sort_fn fn) {
    // Caso 1: ponteiro NULL e tamanho 0 ou 1
    fn(NULL, 0);
    int single[] = {42};
    fn(single, 1);
    assert(single[0] == 42);

    // Caso 2: vetor aleatorio
    int a[] = {38, 27, 43, 3, 9, 82, 10};
    int exp_a[] = {3, 9, 10, 27, 38, 43, 82};
    fn(a, 7);
    assert_sorted_equal(a, exp_a, 7);

    // Caso 3: ja ordenado
    int b[] = {1, 2, 3, 4, 5, 6};
    int exp_b[] = {1, 2, 3, 4, 5, 6};
    fn(b, 6);
    assert_sorted_equal(b, exp_b, 6);

    // Caso 4: ordem decrescente (pior caso)
    int c[] = {9, 7, 5, 3, 1, -2};
    int exp_c[] = {-2, 1, 3, 5, 7, 9};
    fn(c, 6);
    assert_sorted_equal(c, exp_c, 6);

    // Caso 5: elementos repetidos e negativos
    int d[] = {5, -1, 5, 2, -1, 0, 2};
    int exp_d[] = {-1, -1, 0, 2, 2, 5, 5};
    fn(d, 7);
    assert_sorted_equal(d, exp_d, 7);

    printf("[PASS] %s\n", name);
}

int main(void) {
    test_utils();
    printf("[PASS] utils (is_sorted, copy_array)\n");

    test_algorithm("bubble_sort", bubble_sort);
    test_algorithm("selection_sort", selection_sort);
    test_algorithm("insertion_sort", insertion_sort);

    printf("Todos os testes unitários passaram.\n");
    return 0;
}