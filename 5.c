#include <stdio.h>

long long perrin_recursive(int n) {
    if (n == 0) return 3;
    if (n == 1) return 0;
    if (n == 2) return 2;
    return perrin_recursive(n - 2) + perrin_recursive(n - 3);
}

long long perrin_iterative(int n) {
    if (n == 0) return 3;
    if (n == 1) return 0;
    if (n == 2) return 2;

    long long p0 = 3, p1 = 0, p2 = 2, current = 0;
    for (int i = 3; i <= n; i++) {
        current = p0 + p1;
        p0 = p1;
        p1 = p2;
        p2 = current;
    }
    return p2;
}

int main(void) {
    int n;
    char extra;

    while (1) {
        printf("Введите неотрицательное целое число: ");
        
        if (scanf("%d%c", &n, &extra) != 2 || extra != '\n') {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }
        if (n < 0) {
            printf("номер элемента не может быть отрицательным\n");
            continue;
        }
        break;
    }

    printf("Итеративный результат P(%d) = %lld\n", n, perrin_iterative(n));
    printf("Рекурсивный результат P(%d) = %lld\n", n, perrin_recursive(n));

    return 0;
}