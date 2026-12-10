#include "Queue.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void QueueNew(Queue *q, int elemSize, DequeFreeFn freeFn)
{

}

void QueueDispose(Queue *q)
{

}

void QueueCopy(Queue *dest, const Queue *src, DequeCopyFn copyFn)
{

}

void *QueueFront(const Queue *q)
{

}

void *QueueBack(const Queue *q)
{

}

bool QueueIsEmpty(const Queue *q)
{

}

int QueueSize(const Queue *q)
{

}

void QueuePush(Queue *q, const void *elemAddr)
{

}

void QueuePushRange(Queue *q, const void *elemsAddr, int count)
{

}

void *QueueEmplace(Queue *q)
{

}

void QueuePop(Queue *q)
{

}

void QueueSwap(Queue *q1, Queue *q2)
{

}

int QueueCompare(const Queue *q1, const Queue *q2, DequeCmpFn cmpFn)
{

}
