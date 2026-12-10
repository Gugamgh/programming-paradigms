#ifndef PRIORITYQUEUE_H_INCLUDED
#define PRIORITYQUEUE_H_INCLUDED

#include <stdbool.h>
#include "../Vector/Vector.h"

/* Returns <0, 0 or >0, like strcmp. The largest element comes out first. */
typedef int (*PriorityQueueCmpFn)(const void *elemAddr1, const void *elemAddr2);

/* Like std::priority_queue: a binary max-heap stored in a Vector. */
typedef struct {
    Vector heap;
    PriorityQueueCmpFn cmpFn;
} PriorityQueue;

/* Creates an empty priority queue of elements that are elemSize bytes each. */
void PriorityQueueNew(PriorityQueue *pq, int elemSize, PriorityQueueCmpFn cmpFn, VectorFreeFn freeFn);

/* Frees every element and the queue's memory. */
void PriorityQueueDispose(PriorityQueue *pq);

/* Makes dest (not yet created) an independent copy of src. */
void PriorityQueueCopy(PriorityQueue *dest, const PriorityQueue *src, VectorCopyFn copyFn);

/* Returns the address of the largest element. Queue must not be empty. */
void *PriorityQueueTop(const PriorityQueue *pq);

/* Returns true if the queue has no elements. */
bool PriorityQueueIsEmpty(const PriorityQueue *pq);

/* Returns the number of elements. */
int PriorityQueueSize(const PriorityQueue *pq);

/* Copies the element at elemAddr into the queue. */
void PriorityQueuePush(PriorityQueue *pq, const void *elemAddr);

/* Pushes count elements stored back to back at elemsAddr. */
void PriorityQueuePushRange(PriorityQueue *pq, const void *elemsAddr, int count);

/* Frees the largest element. Queue must not be empty. */
void PriorityQueuePop(PriorityQueue *pq);

/* Exchanges the contents of two priority queues. */
void PriorityQueueSwap(PriorityQueue *pq1, PriorityQueue *pq2);

#endif // PRIORITYQUEUE_H_INCLUDED
