
#include "packed_vector.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>


#define N_TH(base, i, max_size) ((char*)(base) + (i) * ((max_size) + (sizeof(int))))

void VectorInit(Vector* v) {
	v->alloc_len = 4;
	v->log_len = 0;
	v->elem_max_size = 10;
	v->elems = malloc(v->alloc_len * (v->elem_max_size + sizeof(int)));
}

void VectorDestroy(Vector* v) {
	if (v->FreeFn != NULL) {
		for (int i = 0; i < v->log_len; i++) {
			void* i_th = N_TH(v->elems, i, v->elem_max_size);
			free(i_th);
		}
	}
	free(v->elems);
}

void resize(Vector* v, int new_max) {
	void* new_elems = malloc(v->alloc_len * (new_max + sizeof(int)));
	for (int i = 0; i < v->log_len; i++) {
		memcpy(N_TH(new_elems, i, new_max), N_TH(v->elems, i, v->elem_max_size),
			*(int*)(N_TH(v->elems, i + 1, v->elem_max_size) - sizeof(int))
		);
		memcpy(N_TH(new_elems, i + 1, new_max) - sizeof(int), N_TH(v->elems, i + 1, v->elem_max_size) - sizeof(int), sizeof(int));
	}

	v->elems = new_elems;
	v->elem_max_size = new_max;

}

void VectorInsert(Vector* v, int index, int elem_size, void* elem, FreeFn free_fn) {
	v->FreeFn = free_fn;
	if (v->log_len == v->alloc_len) {
		v->alloc_len *= 2;
		v->elems = realloc(v->elems, v->alloc_len * (v->elem_max_size + sizeof(int)));
	}
	if (elem_size > v->elem_max_size) {
		resize(v, elem_size);
	}

	void* curr_ith = N_TH(v->elems, index, v->elem_max_size);
	memmove((char*)curr_ith + v->elem_max_size + sizeof(int), (char*)curr_ith,
		(v->log_len - index) * (v->elem_max_size + sizeof(int))
	);
	memcpy((char*)curr_ith, (char*)elem, elem_size);
	*(int*)((char*)curr_ith + v->elem_max_size) = elem_size;
	v->log_len++;
}

void VectorRemove(Vector* v, int index) {
	void* curr_ith = N_TH(v->elems, index, v->elem_max_size);
	if (v->FreeFn != NULL) v->FreeFn(curr_ith);
	memmove(curr_ith, (char*)curr_ith + v->elem_max_size + sizeof(int),
		(v->log_len - index - 1) * (v->elem_max_size + sizeof(int)));
	v->log_len--;
}

void* VectorGet(Vector* v, int index, int* elem_size) {
	void* at_index = N_TH(v->elems, index, v->elem_max_size);
	*elem_size = *(int*)((char*)at_index + v->elem_max_size);
	return at_index;
}

void VectorRotate(Vector* v, int index) {
	// for(int i = v->log_len - 1 ; i >= index; i--) {
	// 	void *i_th = N_TH(v->elems, i, v->elem_max_size);
	// 	int size = *(int *)((char *)i_th + v->elem_max_size);
	// 	VectorInsert(v, 0, size, i_th, v->FreeFn);
	// 	v->log_len--;
	// }

	void* tmp = malloc((v->log_len - index) * (v->elem_max_size + sizeof(int)));
	void* from_idx = N_TH(v->elems, index, v->elem_max_size);
	memcpy(tmp, from_idx, (v->log_len - index) * (v->elem_max_size + sizeof(int)));
	void* dst = N_TH(v->elems, v->log_len - index, v->elem_max_size);
	void* start = v->elems;
	memmove(dst, start, index * (v->elem_max_size + sizeof(int)));
	memcpy(start, tmp, (v->log_len - index) * (v->elem_max_size + sizeof(int)));
}

void VectorMap(Vector* v, MapFn map_fn, void* aux) {
	v->MapFn = map_fn;
	for (int i = 0; i < v->log_len; i++) {
		void* i_th = N_TH(v->elems, i, v->elem_max_size);
		int size = *(int*)((char*)N_TH(v->elems, i, v->elem_max_size) + v->elem_max_size);
		v->MapFn(i, size, i_th, aux);
	}
}