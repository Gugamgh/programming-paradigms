#ifndef INTSTACK_H_INCLUDED
#define INTSTACK_H_INCLUDED

#include <stdbool.h>

typedef struct {
    int *elems;
    int logicalLen;
    int allocLen;
} IntStack;

void IntStackNew(IntStack *s);
void IntStackDispose(IntStack *s);

void IntStackPush(IntStack *s, int value);
void IntStackPop(IntStack *s);
int IntStackTop(const IntStack *s);

bool IntStackIsEmpty(const IntStack *s);
int IntStackSize(const IntStack *s);

void IntStackSwap(IntStack *s1, IntStack *s2);

#endif // INTSTACK_H_INCLUDED
