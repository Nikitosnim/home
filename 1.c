#include <stdio.h>
<<<<<<< HEAD

int main(void) {
    int iter = 1;
    for (double x = 1.0; x <= 5.01; x += 1.0) {
        double y = x * x;
        printf("%d\t%.4f\t%.4f\n", iter, x, y);
        iter++;
    }
=======
#include <ctype.h>

int main(void) {
    int ch;
    int spaces = 0, newlines = 0, others = 0;

    printf("Введите текст (для завершения введите '#'):\n");

    while ((ch = getchar()) != '#') {
        if (ch == '\n') {
            newlines++;
        } else if (isspace(ch)) { // Проверка на пробельный символ через <ctype.h>
            spaces++;
        } else {
            others++;
        }
    }

    printf("Пробелов: %d\n", spaces);
    printf("Символов новой строки: %d\n", newlines);
    printf("Остальных символов: %d\n", others);

>>>>>>> e165840 (pw6)
    return 0;
}