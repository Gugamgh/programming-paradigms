#include "sorted_map.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INITIAL_CAP 10
#define BLOCK_SIZE(m) ((m)->keySize + (m)->valSize)
#define NKEY(m, n) ((char*)(m)->data + (n) * BLOCK_SIZE(m))
#define NVAL(m, n) ((char*)(m)->data + (n) * BLOCK_SIZE(m) + (m)->keySize)

void SortedMapInit(SortedMap* m, int key_size, int value_size, CmpFn key_cmp_fn, FreeFn key_free_fn, FreeFn value_free_fn) {
  m->keySize = key_size;
  m->valSize = value_size;
  m->key_cmp_fn = key_cmp_fn;
  m->key_free_fn = key_free_fn;
  m->value_free_fn = value_free_fn;
  m->alocLen = INITIAL_CAP;
  m->data = malloc(INITIAL_CAP * BLOCK_SIZE(m));
  m->logLen = 0;
}

void SortedMapDestroy(SortedMap* m) {
  for(int i = 0; i < m->logLen; i++) {
    if(m->key_free_fn != NULL) {
      m->key_free_fn(NKEY(m, i));
    }
    if(m->value_free_fn != NULL) {
      m->value_free_fn(NVAL(m, i));
    }
  }
  free(m->data);
}

static void SortedMapGrow(SortedMap* m){
  if(m->logLen == m->alocLen) {
    m->alocLen *= 2;
    m->data = realloc(m->data, m->alocLen * BLOCK_SIZE(m));
  }
}

void SortedMapInsert(SortedMap* m, void* key, void* value) {
  SortedMapGrow(m);

  char* target = m->data;
  int indx;
  for(int i = 0; i < m->logLen; i++) {
    int ans = m->key_cmp_fn(NKEY(m, i), key);
    if(ans == 0) {
      if(m->value_free_fn != NULL) m->value_free_fn(NVAL(m, i));
      if(m->key_free_fn != NULL)m->key_free_fn(key);
      memcpy(NVAL(m, i), value, m->valSize);
      return;
    }else if(ans > 0){
      indx = i;
      break;
    }
  }
  int i = indx;
  memmove(NKEY(m, i + 1), NKEY(m, i), BLOCK_SIZE(m) * (m->logLen - i));
  memcpy(NKEY(m, i), key, m->keySize);
  memcpy(NVAL(m, i), value, m->valSize);
  m->logLen++;

}

void* SortedMapGet(SortedMap* m, int index) {
  return NKEY(m, index);
}

bool SortedMapPop(SortedMap* m, void* key, void* out_value) {

  for(int i = 0; i < m->logLen; i++) {
    int ans = m->key_cmp_fn(NKEY(m, i), key);
    if(ans == 0) {
      memcpy(out_value, NVAL(m, i), m->valSize);
      if(m->value_free_fn != NULL) m->value_free_fn(NVAL(m, i));
      if(m->key_free_fn != NULL)m->key_free_fn(NKEY(m, i));
      memmove(NKEY(m, i), NKEY(m , i + 1),BLOCK_SIZE(m) * (m->logLen - i - 1));
      m->logLen--;
      return true;
    }
  }
  return false;
}

int SortedMapSize(SortedMap* m) {
  return m->logLen;
}
