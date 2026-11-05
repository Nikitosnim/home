#include <stdio.h>
<<<<<<< HEAD

#define HEIGHT 5
=======
#include <wchar.h>
#include <locale.h>
#include <math.h>

int main(void) {
    setlocale(LC_ALL, ""); 

    wint_t ch;
    int count = 0;

    wprintf(L"Введите текст (для завершения введите '#'):\n");

    while ((ch = getwchar()) != L'#') {
        int code = (int)ch;
        int root = (int)sqrt(code);

        // Проверяем, равен ли квадрат целого корня коду символа
        if (root * root == code) {
            count++;
        }
    }

    wprintf(L"Количество символов, чей Unicode-код является полным квадратом: %d\n", count);
>>>>>>> e165840 (pw6)

int main(void) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < HEIGHT - 1 - i; j++) {
            printf(" ");
        }
        for (int k = 0; k < HEIGHT; k++) {
            printf("+");
        }
        printf("\n");
    }
    return 0;
}
