#include <stdio.h>

int main() {
    char list[3][10] = {
        "Cat",
        "Computer",
        "Dog"
    };

    printf("Word at row index 0: %s\n", list[0]);
    printf("Word at row index 1: %s\n", list[1]);

    printf("Letter at row 1, col 3: %c\n", list[1][3]);

    return 0;
}
