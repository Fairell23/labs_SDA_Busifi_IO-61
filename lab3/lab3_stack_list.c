#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

void init(Stack *s) { s->top = NULL; }
int is_empty(Stack *s) { return s->top == NULL; }
int push(Stack *s, int value) {
    Node *node = malloc(sizeof(Node));
    if (!node) return 0;
    node->data = value;
    node->next = s->top;
    s->top = node;
    return 1;
}
int pop(Stack *s, int *value) {
    if (is_empty(s)) return 0;
    Node *node = s->top;
    *value = node->data;
    s->top = node->next;
    free(node);
    return 1;
}
void clear(Stack *s) {
    int value;
    while (pop(s, &value)) {}
}

int evaluate(const char *expr, int *result) {
    Stack s;
    init(&s);
    int i = 0, a, b, value, tokens = 0;
    while (expr[i]) {
        if (expr[i] == ' ' || expr[i] == '\t' || expr[i] == '\n') { i++; continue; }
        if (expr[i] >= '0' && expr[i] <= '9') {
            if (!push(&s, expr[i] - '0')) { clear(&s); return 0; }
            tokens++; i++; continue;
        }
        if (expr[i] == '+' || expr[i] == '-') {
            if (!pop(&s, &b) || !pop(&s, &a)) { clear(&s); return 0; }
            value = expr[i] == '+' ? a + b : a - b;
            if (!push(&s, value)) { clear(&s); return 0; }
            tokens++; i++; continue;
        }
        clear(&s);
        return 0;
    }
    if (tokens == 0 || !pop(&s, result) || !is_empty(&s)) { clear(&s); return 0; }
    clear(&s);
    return 1;
}

int main(void) {
    int choice, result, value;
    char expression[256];
    Stack s;
    printf("1 - Obchyslyty postfix-vyraz\n2 - Test pop z porozhnogo steka\nVybir: ");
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
    }
    return 0;
}
