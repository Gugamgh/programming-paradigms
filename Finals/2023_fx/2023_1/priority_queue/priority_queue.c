// #include "priority_queue.h"

// #include <assert.h>
// #include <stdlib.h>
// #include <string.h>


// #define K_ELEM(pq, k) ((char*)(pq)->base + (k) * (pq)->elem_size)

// void PriorityQueueInit(PriorityQueue* pq, int elem_size, int capacity, CmpFn cmp_fn, FreeFn free_fn) {
//   // IMPLEMENT
//   pq->elem_size = elem_size;
//   pq->capacity = capacity;
//   pq->cmp_fn = cmp_fn;
//   pq->free_fn = free_fn;
//   pq->log_len = 0;
//   pq->base = malloc(capacity * pq->elem_size);
// }

// void PriorityQueueDestroy(PriorityQueue* pq) {
//   for(int i = 0;i < pq->log_len;i++){
//     if(pq->free_fn != NULL) pq->free_fn(K_ELEM(pq, i));
//   }
//   free(pq->base);
// }

// int PriorityQueueNumElems(PriorityQueue* pq) {
//   return pq->log_len;
// }

// int smallest(PriorityQueue* pq){
//   int indx = 0, cmp_res;
//   for(int i = 1;i < pq->log_len;i++){
//     cmp_res = pq->cmp_fn(K_ELEM(pq, indx), K_ELEM(pq, i));
//     if(cmp_res > 0){
//       indx = i;
//     }
//   } 

//   return indx;
// }

// bool PriorityQueuePush(PriorityQueue* pq, void* elem) {
//   if(pq->capacity == pq->log_len){
//     int smallest_indx = smallest(pq);
//     int cmp_res = pq->cmp_fn(K_ELEM(pq, smallest_indx), elem);
//     if(cmp_res < 0){
//       if(pq->free_fn != NULL) pq->free_fn(K_ELEM(pq, smallest_indx));
//       memmove(K_ELEM(pq, smallest_indx), K_ELEM(pq, pq->log_len - 1), pq->elem_size);
//       memcpy(K_ELEM(pq, pq->log_len - 1), elem, pq->elem_size);
//       return true;
//     }
//     return false;
//   }else{
//     memcpy(K_ELEM(pq, pq->log_len), elem, pq->elem_size);
//     pq->log_len++;
//     return true;
//   }
// }

// void PriorityQueuePop(PriorityQueue* pq, void* elem) {
//   int indx = 0, cmp_res;
//   for(int i = 1;i < pq->log_len;i++){
//     cmp_res = pq->cmp_fn(K_ELEM(pq, indx), K_ELEM(pq, i));
//     if(cmp_res < 0){
//       indx = i;
//     }
//   } 

//   memcpy(elem, K_ELEM(pq, indx), pq->elem_size);
//   memmove(K_ELEM(pq, indx), K_ELEM(pq, pq->log_len - 1), pq->elem_size);
//   pq->log_len--;
// }

// void PriorityQueueSetCapacity(PriorityQueue* pq, int capacity) {
//   if(pq->capacity < capacity){
//     pq->capacity = capacity;
//     pq->base = realloc(pq->base, pq->capacity * pq->elem_size);
//     return;  
//   }
//   pq->capacity = capacity;
//   int smallest_indx;
//   if(pq->log_len > capacity){
//     while(pq->log_len != capacity){
//       smallest_indx = smallest(pq);
//       if(pq->free_fn != NULL) pq->free_fn(K_ELEM(pq, smallest_indx));
//       memmove(K_ELEM(pq, smallest_indx), K_ELEM(pq, pq->log_len - 1), pq->elem_size);
//       pq->log_len--;
//     }
//   }
  
// }
