#include "vector.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define ELEM(v, i) (((char*)((v)->_base)) + ((v)->_elem_size) * (i))

void VectorInit(Vector* v, int elem_size, FreeFn free_fn) {
  v->_elem_size = elem_size;
  v->_free_fn = free_fn;
  v->_log_len = 0;
  v->_alloc_len = 1;
  v->_base = malloc(v->_alloc_len * elem_size);
  assert(v->_base != NULL);
}

void VectorDestroy(Vector* v) {
  if (v->_free_fn != NULL) {
    for (int i = 0; i < v->_log_len; ++i) {
      v->_free_fn(ELEM(v, i));
    }
  }
  free(v->_base);
}

void VectorAppend(Vector* v, void* elem) {
  if (v->_log_len == v->_alloc_len) {
    v->_alloc_len *= 2;
    v->_base = realloc(v->_base, v->_alloc_len * v->_elem_size);
    assert(v->_base != NULL);
  }
  memcpy(ELEM(v, v->_log_len), elem, v->_elem_size);
  ++v->_log_len;
}

void VectorRemove(Vector* v, int index) {
  assert(0 <= index && index <= v->_log_len);
  if (v->_free_fn != NULL) {
    v->_free_fn(ELEM(v, index));
  }
  memmove(ELEM(v, index), ELEM(v, index + 1), v->_elem_size * (v->_log_len - index - 1));
  --v->_log_len;
}

void VectorMap(Vector* v, MapFn map_fn, void* aux) {
  for (int i = 0; i < v->_log_len; ++i) {
    map_fn(ELEM(v, i), aux);
  }
}

int VectorSize(Vector* v) {
  return v->_log_len;
}
