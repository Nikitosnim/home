#include <stdio.h>

<<<<<<< HEAD
#define SIZE 8

int main(void) {
    double arr[SIZE];
    
    for (int i = 0; i < SIZE; i++) {
        if (i == 0) {
            arr[i] = 1.0;
        } else {
            arr[i] = arr[i - 1] * 2.0 * (2.0 * i - 1.0) / (i + 1.0);
        }
    }
    
    double min = arr[0];
    for (int i = 1; i < SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    
    for (int i = 0; i < SIZE; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
    
    printf("%.2f\n", min);
    
=======
int main(void) {
    double sales;
    double tier1 = 0.0, tier2 = 0.0, tier3 = 0.0, total_bonus = 0.0;

    printf("Введите объем продаж: ");
    scanf("%lf", &sales);

    if (sales < 0) {
        printf("Ошибка: объем продаж не может быть отрицательным.\n");
        return 0;
    } else if (sales <= 20000.0) {
        tier1 = sales * 0.02;
    } else if (sales <= 100000.0) {
        tier1 = 20000.0 * 0.02;
        tier2 = (sales - 20000.0) * 0.03;
    } else {
        tier1 = 20000.0 * 0.02;
        tier2 = 80000.0 * 0.03; // Диапазон от 20000 до 100000 равен 80000
        tier3 = (sales - 100000.0) * 0.05;
    }

    total_bonus = tier1 + tier2 + tier3;

    printf("\nИсходный объем продаж: %.2f\n", sales);
    printf("Ступень 1 (2%% до 20000): %.2f\n", tier1);
    printf("Ступень 2 (3%% от 20000 до 100000): %.2f\n", tier2);
    printf("Ступень 3 (5%% свыше 100000): %.2f\n", tier3);
    printf("Итоговый бонус: %.2f\n", total_bonus);

>>>>>>> e165840 (pw6)
    return 0;
}