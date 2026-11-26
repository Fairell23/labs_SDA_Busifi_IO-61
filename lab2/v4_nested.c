#include <stdio.h>

int main(void) {
    int n;
    printf("Введіть n (натуральне число): ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Помилка: n має бути натуральним числом.\n");
        return 1;
    }

    double product = 1.0;
    unsigned long long ops = 1;

    int i = 2;
    ops++;
    while (1) {
        ops++;
        if (i > n) break;

        double power = 1.0;
        ops++;
        int j = 0;
        ops++;
        while (1) {
            ops++;
            if (j >= i) break;
            power *= 2.0;
            ops += 2;
            j++;
            ops++;
        }

        double denominator = power - 2.0;
        ops++;
        double term = 1.0 + 1.0 / denominator;
        ops += 3;
        product *= term;
        ops += 2;
        i++;
        ops++;
    }

    printf("Результат: %.7f\n", product);
    printf("Кількість операцій: %llu\n", ops);
    return 0;
}
