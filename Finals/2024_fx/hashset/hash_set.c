#include "hash_set.h"

#include <assert.h>
#include <stdlib.h>

#include "vector.h"
#include <stdlib.h>
#include <string.h>


typedef struct 
{
  FreeFn free_fn;
  CmpFn cmp_fn;
  HashFn hash_fn;
  int elem_size;
  int all_cnt;
  bool contains;
  void *new_elem;
  int new_hash;
  bool added_in_old_bucket;
} Help;

Help help;

typedef struct {
  int hash;
  void *elems;
  int num_members;
  int alloc;
  FreeFn free_fn;
} element;

void HashSetInit(HashSet* s, int elem_size, HashFn hash_fn, CmpFn cmp_fn, FreeFn free_fn) {
  s->elem_size = elem_size;
  s->hash_fn = hash_fn;
  s->cmp_fn = cmp_fn;
  s->free_fn = free_fn;
  VectorInit(&(s->v), sizeof(element), NULL);

 
  help.free_fn = free_fn;
  help.cmp_fn = cmp_fn;
  help.hash_fn = hash_fn;
  help.elem_size = elem_size;
  help.all_cnt = 0;
  help.contains = false;
  help.new_elem = malloc(elem_size);
  help.new_hash = 0;
  help.added_in_old_bucket = false;
}

void free_helper(void *elem, void *aux) {
    element *e = elem;
    for(int i = 0; i < e->num_members; i++) {
      void *curr_elem = (char *)e->elems + i * help.elem_size;
      if(e->free_fn) e->free_fn(curr_elem);
    }
    free(e->elems); //1
}

void HashSetDestroy(HashSet* s) {
  if(s->free_fn) {
    VectorMap(&(s->v), free_helper, NULL);
  }
  VectorDestroy(&(s->v));
}


void insert_helper(void *elem, void *aux) {
  element *e = elem;
  if(e->hash == help.new_hash) {
    if(e->num_members == e->alloc) {
      e->alloc *= 2;
      e->elems = realloc(e->elems, e->alloc * help.elem_size);
    }
    void *e_last = (char *)e->elems + e->num_members * help.elem_size;
    memcpy(e_last, help.new_elem, help.elem_size);
    e->num_members++;
    help.all_cnt++;
    help.added_in_old_bucket = true;
  }
}

void HashSetInsert(HashSet* s, void* elem) {
  if(HashSetContains(s, elem)) return;

  memcpy(help.new_elem, elem, help.elem_size);
  help.new_hash = s->hash_fn(elem);
  help.added_in_old_bucket = false;
  VectorMap(&(s->v), insert_helper, help.new_elem);

  if(!help.added_in_old_bucket) {
    element new;
    new.num_members = 1;
    new.hash = help.new_hash;
    new.free_fn = s->free_fn;
    new.alloc = 4;
    new.elems = malloc(4 * help.elem_size); //2
    memcpy(new.elems, elem, s->elem_size);
    VectorAppend(&(s->v), &new);
    help.all_cnt++;
  }

}

void contains_helper(void *elem, void *aux)  {
  element *e = elem;
  for(int i = 0; i < e->num_members; i++) {
    void *curr = (char *)e->elems + i * help.elem_size; //3
    if(help.cmp_fn(curr, aux) == 0) {
      help.contains = true;
    }
  }
}


bool HashSetContains(HashSet* s, void* elem) {
  help.contains = false;
  VectorMap(&(s->v), contains_helper, elem);
  return help.contains;
}

void remove_helper(void *elem, void *aux) {
  element *e = elem;
  for(int i = 0; i < e->num_members; i++) {
    void *curr = (char *)e->elems + help.elem_size * i;
    if(help.cmp_fn(curr, aux) == 0) {
      if(help.free_fn) help.free_fn(curr);
      memmove(curr, (char *)curr + help.elem_size, help.elem_size * (e->num_members - i - 1));
      help.all_cnt--;
      e->num_members--; //4
    } 
  }
}


void HashSetRemove(HashSet* s, void* elem) {
  if(!HashSetContains(s, elem)) return;

  VectorMap(&(s->v), remove_helper, elem);

}

int HashSetSize(HashSet* s) {
  return help.all_cnt;
}