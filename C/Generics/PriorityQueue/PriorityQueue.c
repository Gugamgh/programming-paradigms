#include "PriorityQueue.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static void PriorityQueueSiftUp(PriorityQueue *pq, int index)
{

}

static void PriorityQueueSiftDown(PriorityQueue *pq, int index)
{

}

void PriorityQueueNew(PriorityQueue *pq, int elemSize, PriorityQueueCmpFn cmpFn, VectorFreeFn freeFn)
{

}

void PriorityQueueDispose(PriorityQueue *pq)
{

}

void PriorityQueueCopy(PriorityQueue *dest, const PriorityQueue *src, VectorCopyFn copyFn)
{

}

void *PriorityQueueTop(const PriorityQueue *pq)
{

}

bool PriorityQueueIsEmpty(const PriorityQueue *pq)
{

}

int PriorityQueueSize(const PriorityQueue *pq)
{

}

void PriorityQueuePush(PriorityQueue *pq, const void *elemAddr)
{

}

void PriorityQueuePushRange(PriorityQueue *pq, const void *elemsAddr, int count)
{

}

void PriorityQueuePop(PriorityQueue *pq)
{

}

void PriorityQueueSwap(PriorityQueue *pq1, PriorityQueue *pq2)
{

}
