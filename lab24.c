#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <locale.h>
#define MAX 100


typedef struct {
    int data[MAX];
    int top;
} IntStack;

void initIntStack(IntStack* s) {
    s->top = -1;
}

int isEmptyInt(IntStack* s) {
    return s->top == -1;
}

void pushInt(IntStack* s, int value) {
    s->data[++s->top] = value;
}

int popInt(IntStack* s) {
    return s->data[s->top--];
}


typedef struct {
    char data[MAX];
    int top;
} CharStack;

void initCharStack(CharStack* s) {
    s->top = -1;
}

int isEmptyChar(CharStack* s) {
    return s->top == -1;
}

void pushChar(CharStack* s, char value) {
    s->data[++s->top] = value;
}

char popChar(CharStack* s) {
    return s->data[s->top--];
}

int applyOperation(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    return 0;
}


void main() {
    setlocale(LC_ALL, "RUS");

    IntStack operands;
    CharStack operations;
    char expr[MAX];
    int i = 0;

    initIntStack(&operands);
    initCharStack(&operations);

    printf("Введите выражение (например 5+3-9=): ");
    scanf("%s", expr);

    while (expr[i] != '=') {

        if (isdigit(expr[i])) {
            pushInt(&operands, expr[i] - '0');
        }

        else if (expr[i] == '+' || expr[i] == '-') {

            if (!isEmptyChar(&operations)) {
                int b = popInt(&operands);
                int a = popInt(&operands);
                char op = popChar(&operations);

                int result = applyOperation(a, b, op);
                pushInt(&operands, result);
            }

            pushChar(&operations, expr[i]);
        }

        i++;
    }

    if (!isEmptyChar(&operations)) {
        int b = popInt(&operands);
        int a = popInt(&operands);
        char op = popChar(&operations);

        int result = applyOperation(a, b, op);
        pushInt(&operands, result);
    }

    printf("Результат: %d\n", popInt(&operands));

    system("pause");
}
