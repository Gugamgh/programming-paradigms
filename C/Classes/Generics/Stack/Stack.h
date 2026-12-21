#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <stdbool.h>

/* Frees whatever an element owns. Pass NULL if elements own nothing. */
typedef void (*StackFreeFn)(void *elemAddr);

/* Deep-copies one element into destAddr. Pass NULL to copy bytes. */
typedef void (*StackCopyFn)(void *destAddr, const void *srcAddr);

/* Returns <0, 0 or >0, like strcmp. Pass NULL to compare bytes. */
typedef int (*StackCmpFn)(const void *elemAddr1, const void *elemAddr2);

typedef struct {
    void *elems;
    int elemSize;
    int logicalLen;
    int allocLen;
    StackFreeFn freeFn;
} Stack;

/* Creates an empty stack of elements that are elemSize bytes each. */
void StackNew(Stack *s, int elemSize, StackFreeFn freeFn);

/* Frees every remaining element and the stack's memory. */
void StackDispose(Stack *s);

/* Makes dest (not yet created) an independent copy of src. */
void StackCopy(Stack *dest, const Stack *src, StackCopyFn copyFn);

/* Returns the address of the top element. Stack must not be empty. */
void *StackTop(const Stack *s);

/* Returns true if the stack has no elements. */
bool StackIsEmpty(const Stack *s);

/* Returns the number of elements. */
int StackSize(const Stack *s);

/* Copies the element at elemAddr onto the top. */
void StackPush(Stack *s, const void *elemAddr);

/* Pushes count elements stored back to back at elemsAddr; the last ends on top. */
void StackPushRange(Stack *s, const void *elemsAddr, int count);

/* Adds an empty slot on top and returns its address for the caller to fill. */
void *StackEmplace(Stack *s);

/* Removes and frees the top element. Stack must not be empty. */
void StackPop(Stack *s);

/* Removes the top element and copies it into elemAddr; the caller now owns it. */
void StackPopInto(Stack *s, void *elemAddr);

/* Exchanges the contents of two stacks. */
void StackSwap(Stack *s1, Stack *s2);

/* Compares two stacks bottom to top. Returns <0, 0 or >0. */
int StackCompare(const Stack *s1, const Stack *s2, StackCmpFn cmpFn);

#endif // STACK_H_INCLUDED
