#include <stdio.h>
#include <stdlib.h>
#include "fun.h"

void func(void) {
    int m[11];
    int x, y;
    int sum = 0;

    printf("\nМассив M:\n");
    for (int i = 0; i < 11; i++) {
        m[i] = rand() % 101 - 50;
        printf("%d ", m[i]);
    }
    printf("\n");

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

    for (int i = 0; i < 11; i++) {
        if (m[i] >= x && m[i] <= y) {
            sum += m[i];
        }
    }

    printf("Сумма элементов в диапазоне [%d, %d]: %d\n\n", x, y, sum);
}
