#ifndef PARADIGMS_PROBLEMS_VECTOR_MULTI_SET_MULTI_SET_H_
#define PARADIGMS_PROBLEMS_VECTOR_MULTI_SET_MULTI_SET_H_

#include "vector.h"

#include <stdbool.h>

typedef int(*CmpFn)(void*, void*);

typedef struct {
  Vector v;
  int elem_size;
  CmpFn cmp_fn;
  FreeFn free_fn;
} MultiSet;

void MultiSetInit(MultiSet* ms, int elem_size, CmpFn cmp_fn, FreeFn free_fn);
void MultiSetDestroy(MultiSet* ms);

// Takes ownership of the given |value|
bool MultiSetInsert(MultiSet* ms, void* value);
// Does not take ownership of the given |value|
bool MultiSetRemove(MultiSet* ms, void* value);
// Does not take ownership of the given |value|
int MultiSetCount(MultiSet* ms, void* value);
int MultiSetSize(MultiSet* ms);

#endif // PARADIGMS_PROBLEMS_VECTOR_MULTI_SET_MULTI_SET_H_
