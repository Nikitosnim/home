#include <stdio.h>

<<<<<<< HEAD
int main(void)
{
    int n;
    while (1)
    {
        if (scanf("%d", &n) != 1 || n <= 0)
        {
            break;
        }
=======
int main(void) {
    int num;
    int count1 = 0, count2 = 0;
    double sum1 = 0.0, sum2 = 0.0;

    printf("Вводите целые числа (0 для завершения):\n");

    while (1) {
        scanf("%d", &num);
        if (num == 0) {
            break;
        }

        if (num >= 10 && num <= 50) {
            count1++;
            sum1 += num;
        } else {
            count2++;
            sum2 += num;
        }
    }

    printf("\nГруппа 1 (от 10 до 50):\n");
    printf("Количество: %d, Среднее: %.2f\n", count1, count1 > 0 ? sum1 / count1 : 0.0);

    printf("\nГруппа 2 (вне диапазона 10..50):\n");
    printf("Количество: %d, Среднее: %.2f\n", count2, count2 > 0 ? sum2 / count2 : 0.0);
>>>>>>> e165840 (pw6)

        double sum = 0.0;
        double term = 1.0;

        for (int i = 1; i <= n; i++)
        {
            term *= 2.0;
            sum += term;
        }

        printf("SUM: %.6f\n", sum);
    }
    return 0;
}