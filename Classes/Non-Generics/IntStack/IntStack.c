#include "IntStack.h"
#include <stdlib.h>
#include <assert.h>

void IntStackNew(IntStack *s)
{
    s->logicalLen = 0;
    s->allocLen = 4;
    s->elems = malloc(s->allocLen * sizeof(int));
    assert(s->elems != NULL);
}

void IntStackDispose(IntStack *s)
{
    free(s->elems);
    s->elems = NULL;
    s->logicalLen = 0;
    s->allocLen = 0;
}

void IntStackPush(IntStack *s, int value)
{
    if (s->logicalLen == s->allocLen) {
        int newAlloc = s->allocLen * 2;
        int *newElems = realloc(s->elems, newAlloc * sizeof(int));
        assert(newElems != NULL);
        s->elems = newElems;
        s->allocLen = newAlloc;
    }

    s->elems[s->logicalLen++] = value;
}

void IntStackPop(IntStack *s)
{
    assert(s->logicalLen > 0);
    s->logicalLen--;
}

int IntStackTop(const IntStack *s)
{
    assert(s->logicalLen > 0);
    return s->elems[s->logicalLen - 1];
}

bool IntStackIsEmpty(const IntStack *s)
{
    return s->logicalLen == 0;
}

int IntStackSize(const IntStack *s)
{
    return s->logicalLen;
}

void IntStackSwap(IntStack *s1, IntStack *s2)
{
    assert(s1 != NULL && s2 != NULL);
    IntStack temp = *s1;
    *s1 = *s2;
    *s2 = temp;
}
