#include "sorted_map.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ELEM_SIZE(m) (((m)->key_size + (m)->value_size))
#define GET_KEY(m,i) ((void*)(m->elems) + (i)*ELEM_SIZE(m))
#define GET_VALUE(m,i) ((void*)GET_KEY((m),(i)) + (m)->key_size)

void SortedMapInit(SortedMap* m, int key_size, int value_size, CmpFn key_cmp_fn, FreeFn key_free_fn, FreeFn value_free_fn) {
    m->key_size = key_size;
    m->value_size = value_size;
    m->key_cmp_fn = key_cmp_fn;
    m->key_free_fn = key_free_fn;
    m->value_free_fn = value_free_fn;

    m->capacity = 5;
    m->elem_count = 0;
    m->elems = malloc(m->capacity * ELEM_SIZE(m));
}

void SortedMapDestroy(SortedMap* m) {
    for(int i = 0; i < m->elem_count; i++){
        if(m->key_free_fn) m->key_free_fn(GET_KEY(m,i));
        if(m->value_free_fn) m->value_free_fn(GET_VALUE(m,i));
    }

    free(m->elems);
}



void SortedMapInsert(SortedMap* m, void* key, void* value) {
    if(m->elem_count == m->capacity){
        m->capacity *= 2;
        m->elems = realloc(m->elems, ELEM_SIZE(m) * m->capacity);
    }

    if(m->elem_count == 0){
        memcpy(GET_KEY(m,0), key, m->key_size);
        memcpy(GET_VALUE(m,0), value, m->value_size);
        m->elem_count++;
        return;
    }

    bool added = false;
    for(int i = 0; i < m->elem_count; i++){
        if(m->key_cmp_fn(key, GET_KEY(m,i)) == 0){
            if(m->value_free_fn) m->value_free_fn(GET_VALUE(m,i));
            memcpy(GET_VALUE(m,i), value, m->value_size);
            return;
        }
        if(m->key_cmp_fn(key, GET_KEY(m,i)) < 0){
            m->elem_count++;
            if(m->elem_count == m->capacity){
                m->capacity *= 2;
                m->elems = realloc(m->elems, ELEM_SIZE(m)* m->capacity);
            }
            memmove(GET_KEY(m,i) + ELEM_SIZE(m), GET_KEY(m,i), (m->elem_count - i - 1)*ELEM_SIZE(m));
            memcpy(GET_KEY(m,i), key, m->key_size);
            memcpy(GET_VALUE(m,i), value, m->value_size);
            added = true;
            break;
        }
    }

    if(!added){
        m->elem_count++;
        if(m->elem_count >= m->capacity){
            m->capacity *= 2;
            m->elems = realloc(m->elems, ELEM_SIZE(m) * m->capacity);
        }
        void* elem = GET_KEY(m,m->elem_count-1);
        memcpy(elem, key, m->key_size);
        memcpy(elem+m->key_size, value, m->value_size);
    }
}

void* SortedMapGet(SortedMap* m, int index) {
    return GET_KEY(m, index);
}

bool SortedMapPop(SortedMap* m, void* key, void* out_value) {
    if(m->elem_count == 0) return false;

    for(int i = 0; i < m->elem_count; i++){
        if(m->key_cmp_fn(key, GET_KEY(m,i)) == 0){
            void* oldVal = GET_VALUE(m,i);
            memcpy(out_value, oldVal, m->value_size);
            if(m->key_free_fn) m->key_free_fn(GET_KEY(m,i));
            memmove(GET_KEY(m,i), GET_KEY(m,i) + ELEM_SIZE(m), (m->elem_count - i - 1)*ELEM_SIZE(m));
            m->elem_count--;
            return true;
        }
    }
    return false;
}

int SortedMapSize(SortedMap* m) {
    return m->elem_count;
}
