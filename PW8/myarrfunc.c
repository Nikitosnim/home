#include "myarrfunc.h"
#include <stdio.h>

void print_array(const int *arrptr, size_t n) {
    printf("\nИндекс | Значение   | Адрес\n");
    printf("-------+------------+------------------\n");
    for (size_t i = 0; i < n; i++) {
        printf("%6zu | %10d | %p\n", i, *(arrptr + i), (const void *)(arrptr + i));
    }
}

size_t find_indices_above_k(const int *arrptr, size_t n, int k, size_t *out_indices) {
    size_t count = 0;
    for (size_t i = 0; i < n; i++) {
        if (*(arrptr + i) > k) {
            *(out_indices + count) = i;
            count++;
        }
    }
    return count;
}

// находит индексы всех элементов массива, которые расположены строго между мин и макс элементами (не включая),
// записывает эти индексы в массив out_indices и возвращает их количество
int find_indices_between_min_max(const int *arrptr, size_t n, size_t *out_indices) {
    if (n == 0) return -1;

    size_t min_idx = 0;
    size_t max_idx = 0;

    for (size_t i = 1; i < n; i++) {
        if (*(arrptr + i) < *(arrptr + min_idx)) {
            min_idx = i;
        }
        if (*(arrptr + i) > *(arrptr + max_idx)) {
            max_idx = i;
        }
    }

    // Если все элементы одинаковые
    if (min_idx == max_idx) {
        return -1;
    }

    size_t start = (min_idx < max_idx) ? min_idx : max_idx;
    size_t end   = (min_idx > max_idx) ? min_idx : max_idx;

    int count = 0;
    for (size_t i = start + 1; i < end; i++) {
        *(out_indices + count) = i;
        count++;
    }

    return count;
}

// вычисляет сумму всех элементов массива, значения которых строго больше k,
// записывает эту сумму по переданному указателю sum и возвращает флаг, нашелся ли хотя бы один такой элемент
int sum_above_k(const int *arrptr, size_t n, int k, long long *sum) {
    *sum = 0;
    int found = 0;
    for (size_t i = 0; i < n; i++) {
        if (*(arrptr + i) > k) {
            *sum += *(arrptr + i);
            found = 1;
        }
    }
    return found;
}