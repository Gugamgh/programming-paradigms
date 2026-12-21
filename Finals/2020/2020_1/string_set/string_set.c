#include "string_set.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "vector.h"



typedef struct {
  char* str;
  int count;
}myElem;

void myFree(void* a){
  myElem* elem = a;
  free(elem->str);
}

void StringSetInit(StringSet* s) {
  VectorInit(s, sizeof(char*) + sizeof(int), myFree);
}

void StringSetDestroy(StringSet* s) {
  VectorDestroy(s);
}
typedef struct {
  char* elem;
  bool found;
}insertAux;
void insertMap(void* a, void* b){
  myElem* elem = a;
  insertAux* aux = b;
  int cmp = strcmp(elem->str, aux->elem);
  if(cmp == 0){
    aux->found = true;
    elem->count++;
  }

}
bool StringSetInsert(StringSet* s, char* elem) {
  insertAux aux;
  aux.elem = elem;
  aux.found = false;
  VectorMap(s, insertMap, &aux);
  if(aux.found){
    free(elem);
    
  } else {
    
    myElem a;
    memmove(&a.str, &elem, sizeof(char*));
    //a.str = elem;
    a.count = 1;
    VectorAppend(s, &a);
  }

  return !aux.found;
}
void containsMap(void* a, void* b){
  myElem* elem = a;
  insertAux* aux = b;
  int cmp = strcmp(elem->str, aux->elem);
  if(cmp == 0){
    aux->found = true;
  }
}
typedef struct {
  char* elem;
  bool notLeft;
  int index;
}removeAux;
void mapRemove(void* a, void* b){
  myElem* elem = a;
  removeAux* aux = b;
  int cmp = strcmp(elem->str, aux->elem);
  if(cmp == 0){
    if(elem->count == 1){
      aux->notLeft = true; 
    } else {
      elem->count--;
    }
  }
  if(!aux->notLeft)
    aux->index++;
}
bool StringSetRemove(StringSet* s, char* elem) {
  removeAux aux;
  aux.index = 0;
  aux.elem = elem;
  aux.notLeft = false;
  VectorMap(s, mapRemove, &aux);
  if(aux.notLeft){
    VectorRemove(s, aux.index);
  }
  return aux.notLeft;
}

bool StringSetContains(StringSet* s, char* elem) {
  insertAux aux;
  aux.elem = elem;
  aux.found = false;
  VectorMap(s, containsMap, &aux);
  return aux.found;
}

int StringSetSize(StringSet* s) {
  return VectorSize(s);
}
