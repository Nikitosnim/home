#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

// Вспомогательная функция для вывода матрицы (значения и адреса элементов)
void print_matrix(const int *matptr, size_t rows, size_t cols);

// Функция №4: поиск индексов (строка и столбец) минимального элемента матрицы
// Возвращает 0 при успехе, -1 если матрица пустая
int find_min_indices(const int *matptr, size_t rows, size_t cols, size_t *min_row, size_t *min_col);

// Функция №15: вычисление суммы элементов матрицы, значения которых выше заданного k
// Записывает сумму в *sum; возвращает 1, если элементы найдены, и 0 — если нет
int sum_above_k(const int *matptr, size_t rows, size_t cols, int k, long long *sum);

// Функция №23: поиск индексов последнего положительного элемента матрицы при обходе по строкам
// Возвращает 0 при успехе, -1 если положительных элементов нет
int find_last_positive_indices(const int *matptr, size_t rows, size_t cols, size_t *pos_row, size_t *pos_col);

#endif