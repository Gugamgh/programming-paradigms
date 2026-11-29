#include "Vector.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void VectorGrow(Vector *v)
{

}

void VectorNew(Vector *v, int elemSize, VectorFreeFn freeFn)
{

}

void VectorDispose(Vector *v)
{

}

void VectorCopy(Vector *dest, const Vector *src, VectorCopyFn copyFn)
{

}

void *VectorAt(const Vector *v, int index)
{

}

void *VectorFront(const Vector *v)
{

}

void *VectorBack(const Vector *v)
{

}

void *VectorData(const Vector *v)
{

}

bool VectorIsEmpty(const Vector *v)
{

}

int VectorSize(const Vector *v)
{

}

int VectorCapacity(const Vector *v)
{

}

void VectorReserve(Vector *v, int newCapacity)
{

}

void VectorShrinkToFit(Vector *v)
{

}

void VectorClear(Vector *v)
{

}

void VectorInsert(Vector *v, int index, const void *elemAddr)
{

}

void *VectorEmplace(Vector *v, int index)
{

}

void VectorErase(Vector *v, int index)
{

}

void VectorPushBack(Vector *v, const void *elemAddr)
{

}

void *VectorEmplaceBack(Vector *v)
{

}

void VectorPopBack(Vector *v)
{

}

void VectorResize(Vector *v, int newSize)
{

}

void VectorSwap(Vector *v1, Vector *v2)
{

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
