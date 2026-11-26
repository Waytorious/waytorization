#include <stdio.h>
#include <stdlib.h>
#include "fun.h"

void func(void) {
    int s[4][11];
    int x, y;
    int sum = 0;

    printf("\nМатрица S:\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 11; j++) {
            s[i][j] = rand() % 101 - 50;
            printf("%4d ", s[i][j]);
        }
        printf("\n");
    }

    printf("Введите X и Y: ");
    if (scanf("%d %d", &x, &y) != 2) {
        printf("Ошибка ввода\n");
        return;
    }

    if (x > y) {
        int t = x;
        x = y;
        y = t;
    }

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 11; j++) {
            if (s[i][j] >= x && s[i][j] <= y) {
                sum += s[i][j];
            }
        }
    }

    printf("Сумма элементов в диапазоне [%d, %d]: %d\n\n", x, y, sum);
}
