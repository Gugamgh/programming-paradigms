#include "vector.h"
#include "multi_set.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>


// შეგიძლიათ აღწეროთ ახალი დამხმარე სტრუქტურები და ფუნქციები.


typedef struct {
  void* value; 
  int i;
  int j; 
  int elem_size; 
  CmpFn cmp_fn; 
  Vector* tmp; 
} elemWithCount;  

// gets the count of particualr element in vector 
void getCount(void* elem, void* aux) {
    elemWithCount* ewc = (elemWithCount*)aux; 
    if(ewc->cmp_fn(ewc->value, elem) == 0) {
      ewc->i++; 
    } 
}

void getIndex(void* elem, void* aux) {
      elemWithCount* ewc = (elemWithCount*)aux; 
      if(ewc->cmp_fn(ewc->value, elem) == 0) {
        ewc->j = ewc->i; 
    }
    ewc->i++;  
} 

void getUnique(void* elem, void* aux) {
   elemWithCount* ewc = (elemWithCount*)aux; 
     elemWithCount tewc; 
     tewc.i = 0; 
     tewc.cmp_fn = ewc->cmp_fn; 
     tewc.value = elem; 
     VectorMap(ewc->tmp, getCount, &tewc); 
     if(tewc.i == 0)VectorAppend(ewc->tmp, elem); 
}


void MultiSetInit(MultiSet* ms, int elem_size, CmpFn cmp_fn, FreeFn free_fn) {
      ms->elem_size = elem_size; 
      ms->cmp_fn = cmp_fn; 
      ms->free_fn = free_fn; 
      VectorInit(&ms->v, elem_size, free_fn);
}

void MultiSetDestroy(MultiSet* ms) {
  VectorDestroy(&ms->v);
}

bool MultiSetInsert(MultiSet* ms, void* value) {
   elemWithCount ewc; 
    ewc.value = value; 
    ewc.i = 0; 
    ewc.cmp_fn = ms->cmp_fn; 
    ewc.j = -1; 
    VectorMap(&ms->v, getCount, &ewc);
  VectorAppend(&ms->v, value); 
  if(ewc.i == 0) {
  return true; 
  }
  return false; 
}

bool MultiSetRemove(MultiSet* ms, void* value) {
    elemWithCount ewc; 
    ewc.value = value; 
    ewc.i = 0; 
    ewc.cmp_fn = ms->cmp_fn; 
    ewc.j = -1; 
    int now_count = -1;
    VectorMap(&ms->v, getIndex, &ewc);
    if(ewc.j == -1)return false; 
    VectorRemove(&ms->v, ewc.j);
    ewc.i = 0; 
    ewc.j = -1; 
    VectorMap(&ms->v, getCount, &ewc);
    now_count = ewc.i; 
    return now_count == 0; 
}

int MultiSetCount(MultiSet* ms, void* value) {
    elemWithCount ewc; 
    ewc.value = value; 
    ewc.i = 0; 
    ewc.cmp_fn = ms->cmp_fn; 
    VectorMap(&ms->v, getCount, &ewc);
    return ewc.i; 
}


int MultiSetSize(MultiSet* ms) {
  Vector vct; 
  VectorInit(&vct, ms->elem_size, NULL); 
  elemWithCount ewc;
  ewc.cmp_fn = ms->cmp_fn; 
  ewc.elem_size = ms->elem_size; 
  ewc.tmp = &vct; 
  VectorMap(&ms->v, getUnique, &ewc);
  int size = VectorSize(&vct); 
  VectorDestroy(&vct); 
  return size;
}