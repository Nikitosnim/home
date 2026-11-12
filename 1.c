#include <stdio.h>
#include <ctype.h>

int main(void) {
    int ch; 

    printf(" текст:\n");

    while ((ch = getchar()) != EOF) {
        if (islower(ch)) {
            putchar(ch);
        }
    }

    putchar('\n');
    return 0;
}
