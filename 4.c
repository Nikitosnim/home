#include <stdio.h>
#include <stdbool.h>

bool calc_prod_quot(double *a, double *b) {
    if (*b == 0.0) {
        return false; 
    }
    double temp_a = *a;
    *a = temp_a * (*b); // произведение
    *b = temp_a / (*b); // частное
    return true;
}

int main(void) {
    double x, y;

    while (1) {
        printf("Введите два числа: ");
        if (scanf("%lf %lf", &x, &y) != 2) {
            printf("Ошибка ввода\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }
        if (y == 0.0) {
            printf("деление на ноль невозможно\n");
            continue;
        }
        break;
    }

    printf("Исходные значения: x = %.4f, y = %.4f\n", x, y);

    calc_prod_quot(&x, &y);

    printf("x произведение = %.4f, y частное = %.4f\n", x, y);

    return 0;
}