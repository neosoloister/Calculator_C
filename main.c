#include <stdio.h>
#include <ctype.h>

#define STACK_SIZE 1024

typedef struct Double_Stack {
    double array[STACK_SIZE];
    int top;
}   Double_Stack;

typedef struct Char_Stack {
    char array[STACK_SIZE];
    int top;
}   Char_Stack;

void double_push (Double_Stack *stack, double value) {
    if (stack->top == STACK_SIZE - 1) {
        printf("Stack Overflow.\n");
        return;
    }
    stack->array[++stack->top] = value;
}

double double_pop (Double_Stack *stack) {
    if (stack->top == -1) {
        printf("Stack Empty.\n");
        return 0;
    }
    double pop_value = stack->array[stack->top];
    stack->top--;
    return pop_value;
}

void char_push (Char_Stack *stack, char value) {
    if (stack->top == STACK_SIZE - 1) {
        printf("Stack Overflow.\n");
        return;
    }
    stack->array[++stack->top] = value;
}

char char_pop (Char_Stack *stack) {
    if (stack->top == -1) {
        printf("Stack Empty.\n");
        return 0;
    }
    char pop_value = stack->array[stack->top];
    stack->top--;
    return pop_value;
}

char char_peek(Char_Stack *stack) {
    if (stack->top == -1) return '\0';
    return stack->array[stack->top];
}

int priority (char operator) {
    if (operator == '+' || operator == '-') return 1;
    if (operator == '*' || operator == '/') return 2;
    return 0;
}

double apply(double a, double b, char operator) {
    if (operator == '+') return a + b;
    if (operator == '-') return a - b;
    if (operator == '*') return a * b;
    if (operator == '/') return a / b;
    return 0.0;
}

int main () {
    Double_Stack operand_stack;
    Char_Stack operator_stack;
    while (1) {
        operand_stack.top = -1;
        operator_stack.top = -1;
        char input_buffer[STACK_SIZE];
        fgets(input_buffer, STACK_SIZE, stdin);
        int i = 0;
        while (input_buffer[i] != '\0') {
            char ib = input_buffer[i];
            if (isdigit((unsigned char)input_buffer[i])) {
                double value = 0;
                while (isdigit((unsigned char)input_buffer[i])) {
                    value = value * 10 + (input_buffer[i] - '0');
                    i++;
                }
                double_push(&operand_stack, value);
                continue;
            }
            else if (ib == '+' || ib == '-' || ib == '*' ||ib == '/'){
                while (operator_stack.top != -1 && priority(char_peek(&operator_stack)) >= priority(ib)) {
                    char operator = char_pop(&operator_stack);
                    double b = double_pop(&operand_stack);
                    double a = double_pop(&operand_stack);
                    double_push(&operand_stack, apply(a, b, operator));
                }
                char_push(&operator_stack, ib);
            }
            else if (ib == ' ' || ib == '\n' || ib == '\t') { }
            else {
                printf("Invalid Operator.\n");
            }
            i++;
        }
        while (operator_stack.top != -1) {
            char operator = char_pop(&operator_stack);
            double b = double_pop(&operand_stack);
            double a = double_pop(&operand_stack);
            double_push(&operand_stack, apply(a, b, operator));
        }
        printf("%f\n", double_pop(&operand_stack));
    }
    return 0;
}