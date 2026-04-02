//Brenna Coe
//Bsoto14
//stack.cpp

#include "stack.h"
#include <cstdlib>

pSTACK CreateStack(int capacity) {
    pSTACK stack = (pSTACK) malloc(sizeof(STACK));
    stack->capacity = capacity;
    stack->top = -1;
    stack->S = (int *) malloc(capacity * sizeof(int));
    return stack;
}

void Push(pSTACK stack, int vertexIndex) {
    stack->top++;
    stack->S[stack->top] = vertexIndex;
}

int Pop(pSTACK stack) {
    int vertexIndex = stack->S[stack->top];
    stack->top--;
    return vertexIndex;
}

int IsEmpty(pSTACK stack) {
    return stack->top == -1;
}

void FreeStack(pSTACK stack) {
    free(stack->S);
    free(stack);
}
