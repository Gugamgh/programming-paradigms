#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED

#include <stdbool.h>
#include "../Deque/Deque.h"

/* Like std::queue, this is a thin wrapper around a Deque. */
typedef struct {
    Deque d;
} Queue;

/* Creates an empty queue of elements that are elemSize bytes each. */
void QueueNew(Queue *q, int elemSize, DequeFreeFn freeFn);

/* Frees every element and the queue's memory. */
void QueueDispose(Queue *q);

/* Makes dest (not yet created) an independent copy of src. */
void QueueCopy(Queue *dest, const Queue *src, DequeCopyFn copyFn);

/* Returns the address of the oldest element. Queue must not be empty. */
void *QueueFront(const Queue *q);

/* Returns the address of the newest element. Queue must not be empty. */
void *QueueBack(const Queue *q);

/* Returns true if the queue has no elements. */
bool QueueIsEmpty(const Queue *q);

/* Returns the number of elements. */
int QueueSize(const Queue *q);

/* Copies the element at elemAddr onto the back. */
void QueuePush(Queue *q, const void *elemAddr);

/* Pushes count elements stored back to back at elemsAddr, in order. */
void QueuePushRange(Queue *q, const void *elemsAddr, int count);

/* Adds an empty slot at the back and returns its address for the caller to fill. */
void *QueueEmplace(Queue *q);

/* Frees the front element. Queue must not be empty. */
void QueuePop(Queue *q);

/* Exchanges the contents of two queues. */
void QueueSwap(Queue *q1, Queue *q2);

/* Compares two queues front to back. Returns <0, 0 or >0. Pass NULL to compare bytes. */
int QueueCompare(const Queue *q1, const Queue *q2, DequeCmpFn cmpFn);

#endif // QUEUE_H_INCLUDED
