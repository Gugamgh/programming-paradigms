#include "priority_queue.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>


#define GET_I(pq,i) ((char*)((pq)->elems) + (i)*(pq)->elem_size)

void PriorityQueueInit(PriorityQueue* pq, int elem_size, int capacity, CmpFn cmp_fn, FreeFn free_fn) {
  // IMPLEMENT
  pq->elem_size = elem_size;
  pq->capacity = capacity;
  pq->cmp_fn = cmp_fn;
  pq->free_fn = free_fn;
  
  pq->elem_count = 0;
  pq->elems = malloc(elem_size*capacity);
}

void PriorityQueueDestroy(PriorityQueue* pq) {
  for(int i = 0; i < pq->elem_count; i++){
    if(pq->free_fn) pq->free_fn(GET_I(pq,i));
  }
  free(pq->elems);
}

int PriorityQueueNumElems(PriorityQueue* pq) {
  return pq->elem_count;
}

bool PriorityQueuePush(PriorityQueue* pq, void* elem) {
  if(pq->elem_count < pq->capacity){
    //add
    memcpy(GET_I(pq, pq->elem_count), elem, pq->elem_size);
    pq->elem_count++;
    qsort(pq->elems, pq->elem_count, pq->elem_size, pq->cmp_fn);
    return true;
  }
    //cond add
    if(pq->cmp_fn(GET_I(pq,0), elem) < 0){
      memcpy(GET_I(pq, 0), elem, pq->elem_size);
      qsort(pq->elems, pq->elem_count, pq->elem_size, pq->cmp_fn);
      return true;
    }

  //else
  if(pq->free_fn) pq->free_fn(elem);
  return false;
}

void PriorityQueuePop(PriorityQueue* pq, void* elem) {
  void* src = GET_I(pq, (pq->elem_count)-1);
  memcpy(elem, src, pq->elem_size);
  // if(pq->free_fn) pq->free_fn(src);

  pq->elem_count--;
}

void PriorityQueueSetCapacity(PriorityQueue* pq, int capacity) {
  if(pq->elem_count <= capacity){
    pq->capacity = capacity;
    pq->elems = realloc(pq->elems,capacity);
  }
  else{
    int diff = pq->elem_count - capacity;
    void* newElems = malloc(pq->elem_size * capacity);
    memcpy(newElems, GET_I(pq,diff), capacity*pq->elem_size);
    for(int i = 0; i < diff; i++){
      if(pq->free_fn) pq->free_fn(GET_I(pq,i));
    }
    pq->elems = newElems;
    pq->capacity = capacity;
    pq->elem_count = capacity;
    qsort(pq->elems, pq->capacity, pq->elem_size, pq->cmp_fn);
  }
}
