#include "Deque.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void DequeGrow(Deque *d)
{

}

static int DequeSlot(const Deque *d, int index)
{

}

void DequeNew(Deque *d, int elemSize, DequeFreeFn freeFn)
{

}

void DequeDispose(Deque *d)
{

}

void DequeCopy(Deque *dest, const Deque *src, DequeCopyFn copyFn)
{

}

void *DequeAt(const Deque *d, int index)
{

}

void *DequeFront(const Deque *d)
{

}

void *DequeBack(const Deque *d)
{

}

bool DequeIsEmpty(const Deque *d)
{

}

int DequeSize(const Deque *d)
{

}

void DequeClear(Deque *d)
{

}

void DequePushBack(Deque *d, const void *elemAddr)
{

}

void DequePushFront(Deque *d, const void *elemAddr)
{

}

void *DequeEmplaceBack(Deque *d)
{

}

void *DequeEmplaceFront(Deque *d)
{

}

void DequePopBack(Deque *d)
{

}

void DequePopFront(Deque *d)
{

}

void DequeInsert(Deque *d, int index, const void *elemAddr)
{

}

void DequeErase(Deque *d, int index)
{

}

void DequeResize(Deque *d, int newSize)
{

}

void DequeShrinkToFit(Deque *d)
{

}

void DequeSwap(Deque *d1, Deque *d2)
{

}

int DequeCompare(const Deque *d1, const Deque *d2, DequeCmpFn cmpFn)
{

}
