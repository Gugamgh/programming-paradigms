#include "Vector.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void *ElemAt(const Vector *v, int i)
{
    return (char *)v->elems + i * v->elemSize;
}

static void VectorGrow(Vector *v)
{
    VectorReserve(v, v->allocLen * 2);
}

void VectorNew(Vector *v, int elemSize, VectorFreeFn freeFn)
{
    assert(elemSize > 0);
    v->elemSize = elemSize;
    v->logicalLen = 0;
    v->allocLen = 4;
    v->elems = malloc(v->allocLen * elemSize);
    v->freeFn = freeFn;
    assert(v->elems != NULL);
}

void VectorDispose(Vector *v)
{
    VectorClear(v);
    free(v->elems);
    v->elems = NULL;
    v->allocLen = 0;
}

void VectorCopy(Vector *dest, const Vector *src, VectorCopyFn copyFn)
{
    assert(dest != src);
    dest->allocLen = src->allocLen;
    dest->logicalLen = src->logicalLen;
    dest->elemSize = src->elemSize;
    dest->elems = src->elems;
    dest->freeFn = src->freeFn;

    if (copyFn == NULL) {
        memcpy(dest->elems, src->elems, src->logicalLen * src->elemSize);
    }
    else {
        for (int i = 0; i < src->logicalLen; i++) {
            void *destElem = ElemAt(dest, i);
            void *srcElem = ElemAt(src, i);
            copyFn(dest, src);
        }
    }
}

void *VectorAt(const Vector *v, int index)
{
    assert(index >= 0 && index < v->logicalLen);
    return ElemAt(v, index);
}

void *VectorFront(const Vector *v)
{
    assert(v->logicalLen > 0);
    return VectorAt(v, 0);
}

void *VectorBack(const Vector *v)
{
    assert(v->logicalLen > 0);
    return VectorAt(v, v->logicalLen - 1);
}

void *VectorData(const Vector *v)
{
    return v->elems;
}

bool VectorIsEmpty(const Vector *v)
{
    return v->logicalLen == 0;
}

int VectorSize(const Vector *v)
{
    return v->logicalLen;
}

int VectorCapacity(const Vector *v)
{
    return v->allocLen;
}

void VectorReserve(Vector *v, int newCapacity)
{
    if (newCapacity <= v->allocLen) return;

    void *newElems = realloc(v->elems, newCapacity * v->elemSize);
    assert(newElems != NULL);
    v->elems = newElems;
    v->allocLen = newCapacity;
}

void VectorShrinkToFit(Vector *v)
{
    int newCapacity = v->logicalLen > 0 ? v->logicalLen : 1;
    if (newCapacity == v->allocLen) return;

    void *newElems = realloc(v->elems, newCapacity * v->elemSize);
    assert(newElems != NULL);
    v->elems = newElems;
    v->allocLen = newCapacity;
}

void VectorClear(Vector *v)
{
    if (v->freeFn != NULL) {
        for (int i = 0; i < v->logicalLen; i++) {
            v->freeFn(ElemAt(v, i));
        }
    }

    v->logicalLen = 0;
}

void VectorInsert(Vector *v, int index, const void *elemAddr)
{
    assert(index >= 0 && index <= v->logicalLen);
    if (v->logicalLen == v->allocLen) VectorGrow(v);
    void *src = ElemAt(v, index);
    void *dest = ElemAt(v, index + 1);
    int bytes = (v->logicalLen - index) * v->elemSize;
    memmove(dest, src, bytes);
    memcpy(ElemAt(v, index), elemAddr, v->elemSize);

    v->logicalLen++;
}

void *VectorEmplace(Vector *v, int index)
{

}

void VectorErase(Vector *v, int index)
{
    assert(index >= 0 && index < v->logicalLen);

    void *dest = ElemAt(v, index);
    if (v->freeFn != NULL) v->freeFn(dest);
    void *src = ElemAt(v, index + 1);
    int bytes = (v->logicalLen - index - 1) * v->elemSize;
    memmove(dest, src, bytes);
    v->logicalLen--;
}

void VectorPushBack(Vector *v, const void *elemAddr)
{
    VectorInsert(v, v->logicalLen, elemAddr);
}

void *VectorEmplaceBack(Vector *v)
{
    return VectorEmplace(v, v->logicalLen);
}

void VectorPopBack(Vector *v)
{
    VectorErase(v, v->logicalLen);
}

void VectorResize(Vector *v, int newSize)
{
    if (newSize < v->logicalLen) {

    }
}

void VectorSwap(Vector *v1, Vector *v2)
{
    assert(v1 != NULL && v2 != NULL);
    Vector temp = *v1;
    *v1 = *v2;
    *v2 = temp;
}

int VectorCompare(const Vector *v1, const Vector *v2, VectorCmpFn cmpFn)
{

}

void VectorSort(Vector *v, VectorCmpFn cmpFn)
{

}

int VectorFind(const Vector *v, const void *keyAddr, VectorCmpFn cmpFn, bool isSorted)
{

}

void VectorForEach(Vector *v, VectorMapFn fn, void *auxData)
{

}
