// #include "sorted_map.h"

// #include <assert.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>


// #define FULL_ELEM_SIZE(m) ((m)->key_size + (m)->value_size)
// #define K_ELEM(m, k) ((char*)(m)->base + (k) * FULL_ELEM_SIZE(m))

// void SortedMapInit(SortedMap* m, int key_size, int value_size, CmpFn key_cmp_fn, FreeFn key_free_fn, FreeFn value_free_fn) {
//     m->key_cmp_fn = key_cmp_fn;
//     m->key_free_fn = key_free_fn;
//     m->value_free_fn = value_free_fn;
//     m->key_size = key_size;
//     m->value_size = value_size;
//     m->log_len = 0;
//     m->alloc_len = 10;
//     m->base = malloc(m->alloc_len * FULL_ELEM_SIZE(m));
// }

// void SortedMapDestroy(SortedMap* m) {
//     for(int i = 0;i < m->log_len;i++){
//         if(m->key_free_fn != NULL) m->key_free_fn(K_ELEM(m,i));
//         if(m->value_free_fn != NULL) m->value_free_fn(K_ELEM(m,i) + m->key_size);
//     }
//     free(m->base);
// }

// void grow(SortedMap* m){
//     if(m->alloc_len == m->log_len){
//         m->alloc_len *= 2;
//         m->base = realloc(m->base, m->alloc_len * FULL_ELEM_SIZE(m));
//     }
// }

// void SortedMapInsert(SortedMap* m, void* key, void* value) {
//     grow(m);
//     int cmp_res, indx = m->log_len;
//     for(int i = 0;i < m->log_len;i++){
//         cmp_res = m->key_cmp_fn(K_ELEM(m,i), key);
//         if(cmp_res == 0){
//             //Key is already in the map
//             if(m->value_free_fn != NULL) m->value_free_fn(K_ELEM(m,i) + m->key_size);
//             memcpy(K_ELEM(m,i) + m->key_size, value, m->value_size);
//             if(m->key_free_fn != NULL) m->key_free_fn(key);
//             //if(m->value_free_fn != NULL) m->value_free_fn(value);
//             return;
//         }else if(cmp_res > 0){
//             indx = i;
//             break;
//         }
//     }

//     memmove(K_ELEM(m, indx + 1), K_ELEM(m, indx), (m->log_len - indx) * FULL_ELEM_SIZE(m));
//     memcpy(K_ELEM(m, indx), key, m->key_size);
//     memcpy(K_ELEM(m, indx) + m->key_size, value, m->value_size);
//     m->log_len++;
//     //if(m->key_free_fn != NULL) m->key_free_fn(key);
//     //if(m->value_free_fn != NULL) m->value_free_fn(value);
// }

// void* SortedMapGet(SortedMap* m, int index) {
//     return K_ELEM(m, index);
// }

// bool SortedMapPop(SortedMap* m, void* key, void* out_value) {
//     int cmp_res;
//     for(int i = 0;i < m->log_len;i++){
//         cmp_res = m->key_cmp_fn(K_ELEM(m,i), key);
//         if(cmp_res == 0){
//             //Key is already in the map
//             memcpy(out_value, K_ELEM(m,i) + m->key_size, m->value_size);   
//             if(m->key_free_fn != NULL) m->key_free_fn(K_ELEM(m,i));
//             //if(m->value_free_fn != NULL) m->value_free_fn(K_ELEM(m,i) + m->key_size);
//             memmove(K_ELEM(m,i), K_ELEM(m,i + 1), (m->log_len - i- 1) * FULL_ELEM_SIZE(m));
//             m->log_len--;
//             return true;
//         }
//     }
//     return false;
// }

// int SortedMapSize(SortedMap* m) {
//     return m->log_len;
// }
