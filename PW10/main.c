/* ENCODING: UTF-8 */
#include <stdio.h>
#include "stringfunc.h"

static int str_equal(const char *str1, const char *str2)
{
    size_t i = 0;
    while (str1[i] != '\0' && str2[i] != '\0')
    {
        if (str1[i] != str2[i])
        {
            return 0;
        }
        i++;
    }
    return str1[i] == str2[i];
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Используйте: ./main <маршрут> [параметр] < input > output\n");
        return 2;
    }

    // первый маршрут
    if (str_equal(argv[1], "1"))
    {
        if (argc != 2)
        {
            fprintf(stderr, "маршрут 1 не принимает дополнительных параметров\n");
            return 2;
        }

        int status = task_1(stdin);
        if (status != 0)
        {
            fprintf(stderr, "Ошибка чтения входных данных\n");
            return 1;
        }

        return status;
    }

    // маршрут 2/10
    if (str_equal(argv[1], "2/10"))
    {
        if (argc != 2)
        {
            fprintf(stderr, "маршрут 2/10 не принимает дополнительных параметров\n");
            return 2;
        }

        int status = task_2_10(stdin);
        if (status != 0)
        {
            fprintf(stderr, "Ошибка чтения входных данных\n");
            return 1;
        }

        return status;
    }

    // маршрут 3/5
    if (str_equal(argv[1], "3/5"))
    {
        if (argc != 2)
        {
            fprintf(stderr, "маршрут 3/5 не принимает дополнительных параметров\n");
            return 2;
        }

        int status = task_3_5(stdin);
        if (status != 0)
        {
            fprintf(stderr, "Ошибка чтения входных данных\n");
            return 1;
        }

        return status;
    }

    // маршрут 4/8
    if (str_equal(argv[1], "4/8"))
    {
        if (argc != 2)
        {
            fprintf(stderr, "маршрут 4/8 не принимает дополнительных параметров\n");
            return 2;
        }

        int status = task_4_8(stdin);
        if (status != 0)
        {
            fprintf(stderr, "Ошибка чтения входных данных\n");
            return 1;
        }

        return status;
    }

    fprintf(stderr, "маршрут невходит ввариант студента\n");
    return ERR_NO_ROUTE;
}
