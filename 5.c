#include <stdio.h>
#include <math.h>

int main(void) {
    int choice;
    double x;

    while (1) {
        printf("\n=== КАЛЬКУЛЯТОР СТЕПЕНЕЙ ===\n");
        printf("1. Квадрат числа\n");
        printf("2. Куб числа\n");
        printf("3g. Корень квадратный\n");
        printf("4. Корень кубический\n");
        printf("5. Выход\n");
        printf("Выберите пункт меню: ");

        scanf("%d", &choice);

        if (choice == 5) {
            printf("Выход из программы.\n");
            break; // Завершение цикла while
        }

        if (choice < 1 || choice > 5) {
            printf("Ошибка: некорректный пункт меню! Попробуйте еще раз.\n");
            continue; // Пропуск оставшегося тела цикла и переход к следующей итерации
        }

        printf("Введите число: ");
        scanf("%lf", &x);

        switch (choice) {
            case 1:
                printf("Квадрат числа: %.2f\n", x * x);
                break;
            case 2:
                printf("Куб числа: %.2f\n", x * x * x);
                break;
            case 3:
                if (x < 0) {
                    printf("Ошибка: нельзя извлечь квадратный корень из отрицательного числа.\n");
                } else {
                    printf("Квадратный корень: %.2f\n", sqrt(x));
                }
                break;
            case 4:
                printf("Кубический корень: %.2f\n", cbrt(x));
                break;
        }
>>>>>>> e165840 (pw6)
    }
    return 0;
}