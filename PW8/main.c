#include <stdio.h>
#include <stdlib.h>
#include "myarrfunc.h"

#define MAX_SIZE 100

// Очистка буфера до конца строки; возвращает 0 при EOF, иначе 1
int clear_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
    return ch != EOF;
}

// Безопасный ввод целого числа; возвращает 1 при успехе, 0 при EOF
int read_int(const char *prompt, int *value)
{
    while (1)
    {
        printf("%s", prompt);
        int res = scanf("%d", value);
        if (res == EOF)
        {
            return 0;
        }
        if (res == 1)
        {
            // Проверяем, что после числа нет мусора (например, "12abc")
            int next = getchar();
            if (next == '\n' || next == EOF)
            {
                return 1;
            }
        }
        printf("Ошибка ввода! Введите корректное целое число.\n");
        if (!clear_line())
        {
            return 0;
        }
    }
}

// Безопасный ввод символа пункта меню; возвращает 0 при EOF
int read_menu(char *choice)
{
    int ch;
    // Пропускаем пробелы и переводы строк
    while ((ch = getchar()) == ' ' || ch == '\t' || ch == '\n' || ch == '\r')
    {
    }
    if (ch == EOF)
    {
        return 0;
    }
    *choice = (char)ch;

    // Если введено больше одного символа в строке — считаем ввод неверным
    int next = getchar();
    if (next != '\n' && next != EOF)
    {
        *choice = '\0';
        if (!clear_line())
        {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    int arr[MAX_SIZE];
    size_t indices[MAX_SIZE];
    size_t n = 0;
    int is_filled = 0;
    char choice;

    while (1)
    {
        printf("\n=== МЕНЮ ===\n");
        printf("a - Задать размер массива\n");
        printf("b - Заполнить массив\n");
        printf("c - Представление массива (значения, адреса)\n");
        printf("d - Индексы элементов со значением выше k\n");
        printf("e - Индексы элементов между минимальным и максимальным\n");
        printf("f - Сумма элементов со значением выше k\n");
        printf("g - Выход\n");
        printf("Выберите пункт: ");

        if (!read_menu(&choice))
        {
            printf("\n EOF\n");
            break;
        }

        switch (choice)
        {
        case 'a':
        {
            int temp_n;
            if (!read_int("Введите размер массива (1..100): ", &temp_n))
            {
                printf("\n EOF \n");
                return 0;
            }
            if (temp_n < 1 || temp_n > MAX_SIZE)
            {
                printf("Размер должен быть от 1 до %d.\n", MAX_SIZE);
            }
            else
            {
                n = (size_t)temp_n;
                is_filled = 0;
                printf("Размер массива установлен: %zu\n", n);
            }
            break;
        }

        case 'b':
        {
            if (n == 0)
            {
                printf("Сначала задайте размер массива (пункт a).\n");
                break;
            }
            for (size_t i = 0; i < n; i++)
            {
                char prompt[64];
                snprintf(prompt, sizeof(prompt), "arr[%zu] = ", i);
                if (!read_int(prompt, arr + i))
                {
                    printf("\n EOF \n");
                    return 0;
                }
            }
            is_filled = 1;
            printf("Массив успешно заполнен.\n");
            break;
        }

        case 'c':
        {
            if (!is_filled)
            {
                printf("Массив не заполнен (выполните пункты a и b).\n");
                break;
            }
            print_array(arr, n);
            break;
        }

        case 'd':
        {
            if (!is_filled)
            {
                printf("Массив не заполнен (выполните пункты a и b).\n");
                break;
            }
            int k;
            if (!read_int("Введите пороговое значение k: ", &k))
            {
                printf("\n EOF \n");
                return 0;
            }
            size_t count = find_indices_above_k(arr, n, k, indices);
            if (count == 0)
            {
                printf("Элементов со значением выше %d не найдено.\n", k);
            }
            else
            {
                printf("Индексы элементов выше %d: ", k);
                for (size_t i = 0; i < count; i++)
                {
                    printf("%zu ", *(indices + i));
                }
                printf("\n");
            }
            break;
        }

        case 'e':
        {
            if (!is_filled)
            {
                printf("Массив не заполнен (выполните пункты a и b).\n");
                break;
            }
            int count = find_indices_between_min_max(arr, n, indices);
            if (count == -1)
            {
                printf("Все элементы массива равны — минимум и максимум совпадают.\n");
            }
            else if (count == 0)
            {
                printf("Между минимальным и максимальным элементами нет других элементов.\n");
            }
            else
            {
                printf("Индексы элементов между min и max: ");
                for (int i = 0; i < count; i++)
                {
                    printf("%zu ", *(indices + i));
                }
                printf("\n");
            }
            break;
        }

        case 'f':
        {
            if (!is_filled)
            {
                printf("Массив не заполнен (выполните пункты a и b).\n");
                break;
            }
            int k;
            if (!read_int("Введите пороговое значение k: ", &k))
            {
                printf("\n EOF \n");
                return 0;
            }
            long long sum = 0;
            if (!sum_above_k(arr, n, k, &sum))
            {
                printf("Элементов со значением выше %d не найдено.\n", k);
            }
            else
            {
                printf("Сумма элементов выше %d: %lld\n", k, sum);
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