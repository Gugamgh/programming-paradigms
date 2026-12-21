#include "vector.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define ELEM(v, i) (((char*)((v)->base)) + ((v)->elem_size) * (i))

void VectorInit(Vector* v, int elem_size, FreeFn free_fn) {
  v->elem_size = elem_size;
  v->free_fn = free_fn;
  v->log_len = 0;
  v->alloc_len = 4;
  v->base = malloc(v->alloc_len * elem_size);
  assert(v->base != NULL);
}

void VectorDestroy(Vector* v) {
  if (v->free_fn != NULL) {
    for (int i = 0; i < v->log_len; ++i) {
      v->free_fn(ELEM(v, i));
    }
  }
  free(v->base);
}

void VectorAppend(Vector* v, void* elem) {
  if (v->log_len == v->alloc_len) {
    v->alloc_len *= 2;
    v->base = realloc(v->base, v->alloc_len * v->elem_size);
    assert(v->base != NULL);
  }
  memcpy(ELEM(v, v->log_len), elem, v->elem_size);
  ++v->log_len;
}

void VectorRemove(Vector* v, int index) {
  assert(0 <= index && index <= v->log_len);
  if (v->free_fn != NULL) {
    v->free_fn(ELEM(v, index));
  }
  memmove(ELEM(v, index), ELEM(v, index + 1), v->elem_size * (v->log_len - index - 1));
  --v->log_len;
}

void VectorMap(Vector* v, MapFn map_fn, void* aux) {
  for (int i = 0; i < v->log_len; ++i) {
    map_fn(ELEM(v, i), aux);
  }
}

int VectorSize(Vector* v) {
  return v->log_len;
}
