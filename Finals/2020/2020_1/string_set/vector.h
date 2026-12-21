#ifndef PARADIGMS_PROBLEMS_STRING_SET_VECTOR_H_
#define PARADIGMS_PROBLEMS_STRING_SET_VECTOR_H_

typedef void(*FreeFn)(void* elem);
typedef void(*MapFn)(void* elem, void* aux);

typedef struct {
  void* base;
  int elem_size;
  int log_len;
  int alloc_len;
  FreeFn free_fn;
} Vector;

void VectorInit(Vector* v, int elem_size, FreeFn free_fn);
void VectorDestroy(Vector* v);
void VectorAppend(Vector* v, void* elem);
void VectorRemove(Vector* v, int index);
void VectorMap(Vector* v, MapFn map_fn, void* aux);
int VectorSize(Vector* v);

#endif // PARADIGMS_PROBLEMS_STRING_SET_VECTOR_H_
