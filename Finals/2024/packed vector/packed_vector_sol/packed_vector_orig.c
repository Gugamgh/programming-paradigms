// #include "packed_vector.h"

// #include <assert.h>
// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>
// #include <stdbool.h>


// #define K_ELEM_BASE(v, k) ((char*) (v)->base + (k))
// #define K_ELEM_INT(v, k) ((char*) (v)->int_base + (k) * sizeof(int))
// #define K_ELEM_FREE(v, k) (((char*) (v)->free_base + (k) * sizeof(FreeFn)))

// void VectorInit(Vector* v) {
//   v->log_len = 0;
//   v->alloc_len = 10;
//   v->base = malloc(v->alloc_len * sizeof(void*));
//   v->int_base = malloc(v->alloc_len * sizeof(int));
//   v->free_base = malloc(v->alloc_len * sizeof(FreeFn));
//   //v->free_base = FreeFn[v->alloc_len];
// }

// void VectorDestroy(Vector* v) {
//   int addr = 0;
//   for(int i = 0; i< v->log_len ; i++){
//     if(v->free_base[i] != NULL){
//       v->free_base[i](K_ELEM_BASE(v, addr));
//     }
//     addr += *(int*) K_ELEM_INT(v, i);
//   }

//   free(v->base);
//   free(v->int_base);
//   free(v->free_base);
// }

// void grow(Vector* v){
//   if(v->log_len == v->alloc_len){
//     v->alloc_len *= 2;
//     v->base = realloc(v->base, v->alloc_len * sizeof(void*)); 
//     v->int_base = realloc(v->int_base, v->alloc_len * sizeof(int));
//     v->free_base = realloc(v->free_base, v->alloc_len * sizeof(FreeFn));
//   }
// }

// void VectorInsert(Vector* v, int index, int elem_size, void* elem, FreeFn free_fn) {
//   grow(v);
  
//   int addr = 0;
//   for(int i = 0; i < index; i++){
//     addr += *(int*) K_ELEM_INT(v, i);
//   }

//   int move_size = 0;
//   for(int i = index; i < v->log_len; i++){
//     move_size += *(int*) K_ELEM_INT(v, i);
//   }

//   int curr_elem_size = *(int*) K_ELEM_INT(v, index);
//   memmove(K_ELEM_BASE(v, addr + curr_elem_size), K_ELEM_BASE(v, addr), move_size);

//   FreeFn prev = v->free_base[index];
//   FreeFn temp;
//   for(int i = index + 1; i < v->log_len; i++){
//     temp = v->free_base[i];
//     v->free_base[i] = prev;
//     prev = temp;
//   }

//   //Free_Fn move
//   memmove(K_ELEM_INT(v, index + 1), K_ELEM_INT(v, index), (v->log_len - index) * sizeof(int));

//   memcpy(K_ELEM_BASE(v, addr), elem, elem_size);
  
//   (*(int*) K_ELEM_INT(v, index)) = elem_size;
//   //FreeFrn sheinaxe
//   v->free_base[index] = free_fn;

//   v->log_len++;
// }

// void VectorRemove(Vector* v, int index) {
//   int addr = 0;
//   for(int i = 0; i < index; i++){
//     addr += *(int*) K_ELEM_INT(v, i);
//   }

//   int move_size = 0;
//   for(int i = index + 1; i < v->log_len; i++){
//     move_size += *(int*) K_ELEM_INT(v, i);
//   }

//   int curr_elem_size = *(int*) K_ELEM_INT(v, index);

//   //Unda gavafriot elementi
//   if(v->free_base[index] != NULL){
//     v->free_base[index](K_ELEM_BASE(v, addr));
//   }


//   memmove(K_ELEM_BASE(v, addr), K_ELEM_BASE(v, addr + curr_elem_size), move_size);
//   memmove(K_ELEM_INT(v, index), K_ELEM_INT(v, index + 1), (v->log_len - index - 1) * sizeof(int));
//   //FreeFn move
//   FreeFn next = v->free_base[v->log_len - 1];
//   FreeFn temp;
//   for(int i = v->log_len - 2; i >= index; i--){
//     temp = v->free_base[i];
//     v->free_base[i] = next;
//     next = temp;
//   }

//   v->log_len--;
// }

// void* VectorGet(Vector* v, int index, int* elem_size) {
//   int addr = 0;
//   for(int i = 0; i< index; i++){
//     addr += *(int*) K_ELEM_INT(v, i);
//   }

//   void* val = K_ELEM_BASE(v, addr);
//   (*elem_size) = (* (int*) (K_ELEM_INT(v, index)));

//   return val;
// }

// void VectorRotate(Vector* v, int index) {
//   int addr = 0;
//   for(int i = 0; i < index; i++){
//     addr += *(int*) K_ELEM_INT(v, i);
//   }


//   int move_size = 0;
//   for(int i = index; i < v->log_len; i++){
//     move_size += *(int*) K_ELEM_INT(v, i);
//   }

//   void* temp = malloc(addr);
//   memcpy(temp, v->base, addr);

//   memmove(v->base, K_ELEM_BASE(v, addr), move_size);
//   memmove(K_ELEM_BASE(v, move_size), temp, addr);

//   void* int_tmp = malloc(index * sizeof(int));
//   memcpy(int_tmp, v->int_base, index * sizeof(int));

//   memmove(v->int_base, K_ELEM_INT(v, index), (v->log_len - index) * sizeof(int));  
//   memmove(K_ELEM_INT(v, (v->log_len - index)), int_tmp, index * sizeof(int));


//   FreeFn* free_temp = malloc(index * sizeof(FreeFn));
//   memcpy(free_temp, v->free_base, index * sizeof(FreeFn));

//   memmove(v->free_base, K_ELEM_FREE(v, index), (v->log_len - index) * sizeof(FreeFn));  
//   memmove(K_ELEM_FREE(v, (v->log_len - index)), free_temp, index * sizeof(FreeFn));


//   free(free_temp);
//   free(temp);
//   free(int_tmp);
// }

// void VectorMap(Vector* v, MapFn map_fn, void* aux) {
//   int addr = 0;
//   for(int i = 0; i< v->log_len ; i++){
//     map_fn(i, *(int*) K_ELEM_INT(v, i), K_ELEM_BASE(v, addr), aux);
//     addr += *(int*) K_ELEM_INT(v, i);
//   }
// }
