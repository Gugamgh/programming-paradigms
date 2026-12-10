#ifndef DEQUE_H_INCLUDED
#define DEQUE_H_INCLUDED

#include <stdbool.h>

/* Frees whatever an element owns. Pass NULL if elements own nothing. */
typedef void (*DequeFreeFn)(void *elemAddr);

/* Deep-copies one element into destAddr. Pass NULL to copy bytes. */
typedef void (*DequeCopyFn)(void *destAddr, const void *srcAddr);

/* Returns <0, 0 or >0, like strcmp. */
typedef int (*DequeCmpFn)(const void *elemAddr1, const void *elemAddr2);

/* Circular buffer: the front element is at slot 'head', and indexes wrap around allocLen. */
typedef struct {
    void *elems;
    int elemSize;
    int logicalLen;
    int allocLen;
    int head;
    DequeFreeFn freeFn;
} Deque;

/* Creates an empty deque of elements that are elemSize bytes each. */
void DequeNew(Deque *d, int elemSize, DequeFreeFn freeFn);

/* Frees every element and the deque's memory. */
void DequeDispose(Deque *d);

/* Makes dest (not yet created) an independent copy of src. */
void DequeCopy(Deque *dest, const Deque *src, DequeCopyFn copyFn);

/* Returns the address of the element at index (0 = front). Index must be valid. */
void *DequeAt(const Deque *d, int index);

/* Returns the address of the first element. Deque must not be empty. */
void *DequeFront(const Deque *d);

/* Returns the address of the last element. Deque must not be empty. */
void *DequeBack(const Deque *d);

/* Returns true if the deque has no elements. */
bool DequeIsEmpty(const Deque *d);

/* Returns the number of elements. */
int DequeSize(const Deque *d);

/* Frees every element; the size becomes 0. */
void DequeClear(Deque *d);

/* Copies the element at elemAddr onto the back. */
void DequePushBack(Deque *d, const void *elemAddr);

/* Copies the element at elemAddr onto the front. */
void DequePushFront(Deque *d, const void *elemAddr);

/* Adds an empty slot at the back and returns its address for the caller to fill. */
void *DequeEmplaceBack(Deque *d);

/* Adds an empty slot at the front and returns its address for the caller to fill. */
void *DequeEmplaceFront(Deque *d);

/* Frees the last element. Deque must not be empty. */
void DequePopBack(Deque *d);

/* Frees the first element. Deque must not be empty. */
void DequePopFront(Deque *d);

/* Copies the element at elemAddr into position index, shifting later elements back. */
void DequeInsert(Deque *d, int index, const void *elemAddr);

/* Frees the element at index, shifting later elements forward. */
void DequeErase(Deque *d, int index);

/* Changes the size to newSize: new elements are zeroed, extra ones are freed. */
void DequeResize(Deque *d, int newSize);

/* Shrinks the capacity down to the current size. */
void DequeShrinkToFit(Deque *d);

/* Exchanges the contents of two deques. */
void DequeSwap(Deque *d1, Deque *d2);

/* Compares two deques front to back. Returns <0, 0 or >0. Pass NULL to compare bytes. */
int DequeCompare(const Deque *d1, const Deque *d2, DequeCmpFn cmpFn);

#endif // DEQUE_H_INCLUDED
