#include "matrixfunc.h"
#include <stdio.h>

// вывод матрицы
void print_matrix(const int *matptr, size_t rows, size_t cols) {
    printf("\nМатрица (значение [адрес]):\n");
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            const int *elem_ptr = matptr + i * cols + j;
            printf("%6d [%p]  ", *elem_ptr, (const void *)elem_ptr);
        }
        printf("\n");
    }
}

// поиск индексов минимального элемента матрицы 
int find_min_indices(const int *matptr, size_t rows, size_t cols, size_t *min_row, size_t *min_col) {
    if (rows == 0 || cols == 0) {
        return -1;
    }

    int min_val = *matptr;
    *min_row = 0;
    *min_col = 0;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            int current = *(matptr + i * cols + j);
            if (current < min_val) {
                min_val = current;
                *min_row = i;
                *min_col = j;
            }
        }
    }
    return 0;
}

int sum_above_k(const int *matptr, size_t rows, size_t cols, int k, long long *sum) {
    *sum = 0;
    int found = 0;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            int current = *(matptr + i * cols + j);
            if (current > k) {
                *sum += current;
                found = 1;
            }
        }
    }
    return found;
}

// поиск индексов последнего положительного элемента матрицы при обходе по строкам
int find_last_positive_indices(const int *matptr, size_t rows, size_t cols, size_t *pos_row, size_t *pos_col) {
    int found = 0;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (*(matptr + i * cols + j) > 0) {
                *pos_row = i;
                *pos_col = j;
                found = 1;
            }
        }
    }

    return found ? 0 : -1;
}