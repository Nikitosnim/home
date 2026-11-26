#ifndef MYARRFUNC_H
#define MYARRFUNC_H

#include <stddef.h>

// Вспомогательная функция для вывода массива (значения и адреса)
void print_array(const int *arrptr, size_t n);

// Функция №4: индексы элементов, значения которых выше k
// Возвращает количество найденных элементов (или 0, если таких нет)
size_t find_indices_above_k(const int *arrptr, size_t n, int k, size_t *out_indices);

// Функция №13: индексы элементов между минимальным и максимальным значениями
// Возвращает количество элементов между min и max (или -1, если min и max совпадают)
int find_indices_between_min_max(const int *arrptr, size_t n, size_t *out_indices);

// Функция №22: сумма элементов массива, значения которых выше k
// Записывает результат в *sum; возвращает 1, если элементы найдены, и 0 — если нет
int sum_above_k(const int *arrptr, size_t n, int k, long long *sum);

#endif