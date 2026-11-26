#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CAPACITY 100

typedef struct {
    int data[CAPACITY];
    int top;
} Stack;

void init(Stack *s) { s->top = -1; }
int is_empty(Stack *s) { return s->top == -1; }
int is_full(Stack *s) { return s->top == CAPACITY - 1; }
int push(Stack *s, int value) {
    if (is_full(s)) return 0;
    s->data[++s->top] = value;
    return 1;
}
int pop(Stack *s, int *value) {
    if (is_empty(s)) return 0;
    *value = s->data[s->top--];
    return 1;
}

int evaluate(const char *expr, int *result) {
    Stack s;
    init(&s);
    int i = 0, a, b, value, tokens = 0;
    while (expr[i]) {
        if (expr[i] == ' ' || expr[i] == '\t' || expr[i] == '\n') { i++; continue; }
        if (expr[i] >= '0' && expr[i] <= '9') {
            if (!push(&s, expr[i] - '0')) return 0;
            tokens++; i++; continue;
        }
        if (expr[i] == '+' || expr[i] == '-') {
            if (!pop(&s, &b) || !pop(&s, &a)) return 0;
            value = expr[i] == '+' ? a + b : a - b;
            if (!push(&s, value)) return 0;
            tokens++; i++; continue;
        }
        return 0;
    }
    if (tokens == 0 || !pop(&s, result) || !is_empty(&s)) return 0;
    return 1;
}

int main(void) {
    int choice, result, value, i;
    char expression[256];
    Stack s;
    printf("1 - Obchyslyty postfix-vyraz\n2 - Test pop z porozhnogo steka\n3 - Test perepovnennya steka\nVybir: ");
    if (scanf("%d", &choice) != 1) return 0;
    if (choice == 1) {
        getchar();
        printf("Vvedit vyraz (odnznachni operandy, +, -): ");
        if (!fgets(expression, sizeof(expression), stdin)) return 0;
        if (evaluate(expression, &result)) printf("Rezultat: %d\n", result);
        else printf("Pomylka: nekorektnyy vyraz\n");
    } else if (choice == 2) {
        init(&s);
        if (!pop(&s, &value)) printf("Pomylka: steк porozhniy, pop nemozhlyvyy\n");
    } else if (choice == 3) {
        init(&s);
        for (i = 1; i <= CAPACITY; i++) push(&s, i);
        if (!push(&s, 101)) printf("Pomylka: steк zapovnenyy, dodavannya vidхилено\n");
    }
    return 0;
}
