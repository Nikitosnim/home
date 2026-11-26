#include <stdio.h>
#include "matrixfunc.h"

#define MAX_ROWS 50
#define MAX_COLS 50

// Очистка буфера до конца строки; возвращает 0 при EOF, иначе 1
int clear_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    return ch != EOF;
}

// Безопасный ввод целого числа; возвращает 1 при успехе, 0 при EOF
int read_int(const char *prompt, int *value) {
    while (1) {
        printf("%s", prompt);
        int res = scanf("%d", value);
        if (res == EOF) {
            return 0;
        }
        if (res == 1) {
            int next = getchar();
            if (next == '\n' || next == EOF) {
                return 1;
            }
        }
        printf("Ошибка ввода! Введите корректное целое число.\n");
        if (!clear_line()) {
            return 0;
        }
    }
}

// Безопасный ввод пункта меню (ровно один символ в строке); возвращает 0 при EOF
int read_menu_choice(char *choice) {
    int ch;
    while ((ch = getchar()) == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {}
    if (ch == EOF) {
        return 0;
    }
    *choice = (char)ch;

    int next = getchar();
    if (next != '\n' && next != EOF) {
        *choice = '\0';
        if (!clear_line()) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int mat[MAX_ROWS][MAX_COLS];
    size_t rows = 0;
    size_t cols = 0;
    int is_filled = 0;
    char choice;

    while (1) {
        printf("\n=== МЕНЮ ===\n");
        printf("a - Задать размер матрицы (строки, столбцы)\n");
        printf("b - Заполнить матрицу\n");
        printf("c - Представление матрицы (значения, адреса элементов)\n");
        printf("d - 4: Поиск индексов (строка и столбец) минимального элемента матрицы\n");
        printf("e - 15: Вычисление суммы элементов, значения которых выше заданного k\n");
        printf("f - 23: Поиск индексов последнего положительного элемента матрицы при обходе по строкам\n");
        printf("g - Выход\n");
        printf("Выберите пункт: ");

        if (!read_menu_choice(&choice)) {
            printf("\nОбнаружен EOF. Завершение программы.\n");
            break;
        }

        switch (choice) {
            case 'a': {
                int r, c;
                if (!read_int("Введите количество строк (1..50): ", &r)) {
                    printf("\nОбнаружен EOF. Завершение программы.\n");
                    return 0;
                }
                if (r < 1 || r > MAX_ROWS) {
                    printf("Количество строк должно быть от 1 до %d.\n", MAX_ROWS);
                    break;
                }

                if (!read_int("Введите количество столбцов (1..50): ", &c)) {
                    printf("\nОбнаружен EOF. Завершение программы.\n");
                    return 0;
                }
                if (c < 1 || c > MAX_COLS) {
                    printf("Количество столбцов должно быть от 1 до %d.\n", MAX_COLS);
                    break;
                }

                rows = (size_t)r;
                cols = (size_t)c;
                is_filled = 0;
                printf("Размер матрицы установлен: %zu x %zu\n", rows, cols);
                break;
            }

            case 'b': {
                if (rows == 0 || cols == 0) {
                    printf("Сначала задайте размер матрицы (пункт a).\n");
                    break;
                }
                int *base = &mat[0][0];
                for (size_t i = 0; i < rows; i++) {
                    for (size_t j = 0; j < cols; j++) {
                        char prompt[64];
                        snprintf(prompt, sizeof(prompt), "mat[%zu][%zu] = ", i, j);
                        if (!read_int(prompt, base + i * cols + j)) {
                            printf("\nОбнаружен EOF. Завершение программы.\n");
                            return 0;
                        }
                    }
                }
                is_filled = 1;
                printf("Матрица успешно заполнена.\n");
                break;
            }

            case 'c': {
                if (!is_filled) {
                    printf("Матрица не заполнена (выполните пункты a и b).\n");
                    break;
                }
                print_matrix(&mat[0][0], rows, cols);
                break;
            }

            case 'd': {
                if (!is_filled) {
                    printf("Матрица не заполнена (выполните пункты a и b).\n");
                    break;
                }
                size_t min_r, min_c;
                if (find_min_indices(&mat[0][0], rows, cols, &min_r, &min_c) == 0) {
                    printf("Минимальный элемент находится на позиции: строка = %zu, столбец = %zu\n", min_r, min_c);
                } else {
                    printf("Ошибка: матрица пуста.\n");
                }
                break;
            }

            case 'e': {
                if (!is_filled) {
                    printf("Матрица не заполнена (выполните пункты a и b).\n");
                    break;
                }
                int k;
                if (!read_int("Введите пороговое значение k: ", &k)) {
                    printf("\nОбнаружен EOF. Завершение программы.\n");
                    return 0;
                }
                long long sum = 0;
                if (sum_above_k(&mat[0][0], rows, cols, k, &sum)) {
                    printf("Сумма элементов матрицы выше %d: %lld\n", k, sum);
                } else {
                    printf("Элементов со значением выше %d не найдено.\n", k);
                }
                break;
            }

            case 'f': {
                if (!is_filled) {
                    printf("Матрица не заполнена (выполните пункты a и b).\n");
                    break;
                }
                size_t pos_r, pos_c;
                if (find_last_positive_indices(&mat[0][0], rows, cols, &pos_r, &pos_c) == 0) {
                    printf("Последний положительный элемент находится на позиции: строка = %zu, столбец = %zu\n", pos_r, pos_c);
                } else {
                    printf("В матрице нет положительных элементов.\n");
                }
                break;
            }

            case 'g':
                printf("Выход из программы.\n");
                return 0;

            default:
                printf("Некорректный пункт меню. Выберите букву от a до g.\n");
                break;
        }
    }

    return 0;
}