#include "matrix.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define E(m, i, j) (void*)((char*)(m->mt) + (((i)*m->cols+(j))*m->elem_size))
void MatrixInit(Matrix* m, int elem_size, int rows, int cols, FreeFn free_fn) {
  m->elem_size = elem_size;
  m->rows = rows;
  m->cols = cols;
  m->free_fn = free_fn;
  m->map_fn = NULL;
  m->mt = malloc(m->elem_size * (m->rows * m->cols));
}

void MatrixDestroy(Matrix* m) {
  if(m->free_fn != NULL){
    for(int i = 0; i < m->rows; i++){
      for(int j = 0; j < m->cols; j++){
        m->free_fn(E(m, i, j));
      }
    }
  }
  free(m->mt);
}

int MatrixRows(Matrix* m) {
  return m->rows;
}

int MatrixCols(Matrix* m) {
  return m->cols;
}

void* MatrixGet(Matrix* m, int row, int col) {
  for(int i = 0; i < m->rows; i++){
    for(int j = 0; j < m->cols; j++){
    }
  }
  return E(m, row, col);
}

void MatrixSet(Matrix* m, int row, int col, void* elem) {
  for(int i = 0; i < m->rows; i++){
    for(int j = 0; j < m->cols; j++){
      if(i == row && j == col) {
      }
    }
  }
  void* dst = E(m,row,col); memcpy(dst, elem, m->elem_size); 
  return;
}

void MatrixMap(Matrix* m, MapFn map_fn, void* aux) {
  m->map_fn = map_fn;
  for(int i = 0; i < m->rows; i++){
    for(int j = 0; j < m->cols; j++){
      m->map_fn(E(m, i, j), aux);
    }
  }
}

void MatrixAddRow(Matrix* m) {
  
}

void MatrixAddCol(Matrix* m) {

}

void MatrixShiftRowsBy(Matrix* m, int num_rows) {
  
}
