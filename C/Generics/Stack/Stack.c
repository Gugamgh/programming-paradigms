#include "Stack.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void StackGrow(Stack *s)
{
    int newAlloc = s->allocLen * 2;
    void *newElems = realloc(s->elems, newAlloc * s->elemSize);
    assert(newElems != NULL);
    s->elems = newElems;
    s->allocLen = newAlloc;
}

void StackNew(Stack *s, int elemSize, StackFreeFn freeFn)
{
    assert(elemSize > 0);
    s->elemSize = elemSize;
    s->logicalLen = 0;
    s->allocLen = 4;
    s->elems = malloc(s->allocLen * elemSize);
    s->freeFn = freeFn;
    assert(s->elems != NULL);
}

void StackDispose(Stack *s)
{
    if (s->freeFn != NULL) {
        for (int i = 0; i < s->logicalLen; i++) {
            s->freeFn((char *)s->elems + i * s->elemSize);
        }
    }

    free(s->elems);
    s->elems = NULL;
    s->logicalLen = 0;
    s->allocLen = 0;
}

void StackCopy(Stack *dest, const Stack *src, StackCopyFn copyFn)
{
    assert(dest != src);
    dest->elemSize = src->elemSize;
    dest->logicalLen = src->logicalLen;
    dest->allocLen = src->allocLen;
    dest->freeFn = src->freeFn;
    dest->elems = malloc(dest->allocLen * dest->elemSize);
    assert(dest->elems != NULL);

    if (copyFn == NULL) {
        memcpy(dest->elems, src->elems, src->logicalLen * src->elemSize);
    } else {
        for (int i = 0; i < src->logicalLen; i++) {
            void *destElem = (char *)dest->elems + i * dest->elemSize;
            const void *srcElem = (const char *)src->elems + i * src->elemSize;
            copyFn(destElem, srcElem);
        }
    }
}

void *StackTop(const Stack *s)
{
    assert(s->logicalLen > 0);
    return (char *)s->elems + (s->logicalLen - 1) * s->elemSize;
}

bool StackIsEmpty(const Stack *s)
{
    return s->logicalLen == 0;
}

int StackSize(const Stack *s)
{
    return s->logicalLen;
}

void StackPush(Stack *s, const void *elemAddr)
{
    if (s->logicalLen == s->allocLen) StackGrow(s);

    void *target = (char *)s->elems + s->logicalLen * s->elemSize;
    memcpy(target, elemAddr, s->elemSize);
    s->logicalLen++;
}

void StackPushRange(Stack *s, const void *elemsAddr, int count)
{
    assert(count >= 0);
    while (s->logicalLen + count > s->allocLen) StackGrow(s);

    void *target = (char *)s->elems + s->logicalLen * s->elemSize;
    memcpy(target, elemsAddr, s->elemSize * count);
    s->logicalLen += count;
}

void *StackEmplace(Stack *s)
{
    if (s->logicalLen == s->allocLen) StackGrow(s);

    void *top = (char *)s->elems + s->logicalLen * s->elemSize;
    s->logicalLen++;
    return top;
}

void StackPop(Stack *s)
{
    assert(s->logicalLen > 0);
    s->logicalLen--;

    if (s->freeFn != NULL) {
        void *target = (char *)s->elems + s->logicalLen * s->elemSize;
        s->freeFn(target);
    }
}

void StackPopInto(Stack *s, void *elemAddr)
{
    assert(s->logicalLen > 0);
    s->logicalLen--;
    void *source = (char *)s->elems + s->logicalLen * s->elemSize;
    memcpy(elemAddr, source, s->elemSize);
}

void StackSwap(Stack *s1, Stack *s2)
{
    assert(s1 != NULL && s2 != NULL);
    Stack temp = *s1;
    *s1 = *s2;
    *s2 = temp;
}

int StackCompare(const Stack *s1, const Stack *s2, StackCmpFn cmpFn)
{
    assert(s1->elemSize == s2->elemSize);

    int shorter = s1->logicalLen < s2->logicalLen ? s1->logicalLen : s2->logicalLen;

    for (int i = 0; i < shorter; i++) {
        const void *e1 = (const char *)s1->elems + i * s1->elemSize;
        const void *e2 = (const char *)s2->elems + i * s2->elemSize;

        int result = (cmpFn == NULL) ? memcmp(e1, e2, s1->elemSize)
                                     : cmpFn(e1, e2);
        if (result != 0) return result;
    }

    if (s1->logicalLen < s2->logicalLen) return -1;
    if (s1->logicalLen > s2->logicalLen) return 1;
    return 0;
}
