#include <stdio.h>
#include <math.h>

double diff_abs(double a, double b) {
    return fabs(a) - fabs(b);
}

int main(void) {
    double a, b;
    int res;

    printf("Введите числа:\n");

    while (1) {
        printf("> ");
        res = scanf("%lf %lf", &a, &b);

        if (res == EOF) {
            break;
        }

        if (res != 2) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        printf("Разность модулей: %.4f\n", diff_abs(a, b));
    }

    return 0;
}