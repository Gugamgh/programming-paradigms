#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <stdbool.h>

/* Frees whatever an element owns. Pass NULL if elements own nothing. */
typedef void (*VectorFreeFn)(void *elemAddr);

/* Deep-copies one element into destAddr. Pass NULL to copy bytes. */
typedef void (*VectorCopyFn)(void *destAddr, const void *srcAddr);

/* Returns <0, 0 or >0, like strcmp. */
typedef int (*VectorCmpFn)(const void *elemAddr1, const void *elemAddr2);

/* Called on each element by VectorForEach; auxData is passed through unchanged. */
typedef void (*VectorMapFn)(void *elemAddr, void *auxData);

typedef struct {
    void *elems;
    int elemSize;
    int logicalLen;
    int allocLen;
    VectorFreeFn freeFn;
} Vector;

/* Creates an empty vector of elements that are elemSize bytes each. */
void VectorNew(Vector *v, int elemSize, VectorFreeFn freeFn);

/* Frees every element and the vector's memory. */
void VectorDispose(Vector *v);

/* Makes dest (not yet created) an independent copy of src. */
void VectorCopy(Vector *dest, const Vector *src, VectorCopyFn copyFn);

/* Returns the address of the element at index. Index must be valid. */
void *VectorAt(const Vector *v, int index);

/* Returns the address of the first element. Vector must not be empty. */
void *VectorFront(const Vector *v);

/* Returns the address of the last element. Vector must not be empty. */
void *VectorBack(const Vector *v);

/* Returns the address of the underlying array. */
void *VectorData(const Vector *v);

/* Returns true if the vector has no elements. */
bool VectorIsEmpty(const Vector *v);

/* Returns the number of elements. */
int VectorSize(const Vector *v);

/* Returns how many elements fit before the vector has to grow. */
int VectorCapacity(const Vector *v);

/* Grows the capacity to at least newCapacity. Never shrinks. */
void VectorReserve(Vector *v, int newCapacity);

/* Shrinks the capacity down to the current size. */
void VectorShrinkToFit(Vector *v);

/* Frees every element; the size becomes 0. */
void VectorClear(Vector *v);

/* Copies the element at elemAddr into position index, shifting later elements right. */
void VectorInsert(Vector *v, int index, const void *elemAddr);

/* Opens an empty slot at index and returns its address for the caller to fill. */
void *VectorEmplace(Vector *v, int index);

/* Frees the element at index, shifting later elements left. */
void VectorErase(Vector *v, int index);

/* Copies the element at elemAddr onto the end. */
void VectorPushBack(Vector *v, const void *elemAddr);

/* Adds an empty slot at the end and returns its address for the caller to fill. */
void *VectorEmplaceBack(Vector *v);

/* Frees the last element. Vector must not be empty. */
void VectorPopBack(Vector *v);

/* Changes the size to newSize: new elements are zeroed, extra ones are freed. */
void VectorResize(Vector *v, int newSize);

/* Exchanges the contents of two vectors. */
void VectorSwap(Vector *v1, Vector *v2);

/* Compares two vectors element by element. Returns <0, 0 or >0. Pass NULL to compare bytes. */
int VectorCompare(const Vector *v1, const Vector *v2, VectorCmpFn cmpFn);

/* Sorts the elements using cmpFn. */
void VectorSort(Vector *v, VectorCmpFn cmpFn);

/* Returns the index of an element equal to keyAddr, or -1. Uses binary search if isSorted. */
int VectorFind(const Vector *v, const void *keyAddr, VectorCmpFn cmpFn, bool isSorted);

/* Calls fn on every element, front to back. */
void VectorForEach(Vector *v, VectorMapFn fn, void *auxData);

#endif // VECTOR_H_INCLUDED
