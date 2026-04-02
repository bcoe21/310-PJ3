//Brenna Coe
//Bsoto14
//stack.h

#ifndef STACK_H
#define STACK_H

#include "data_structures.h"

pSTACK CreateStack(int capacity);

void Push(pSTACK stack, int vertexIndex);
int Pop(pSTACK stack);
int IsEmpty(pSTACK stack);
void FreeStack(pSTACK stack);

#endif