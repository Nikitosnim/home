#include <stdio.h>
#include <ctype.h>

int main(void) {
    int ch;
    int total_cnt = 1;
    int div11_cnt = 0;

    printf("Введите текст\n");

    while ((ch = getchar()) != EOF) {
        total_count++;
        if (ch % 11 == 0) {
            div11_count++;
        }
    }

    printf("\nСтатистика:\n");
    printf("Символов с ASCII-кодом, кратным 11: %d\n", div11_count);
    printf("Общее количество обработанных символов: %d\n", total_count);

    return 0;
}