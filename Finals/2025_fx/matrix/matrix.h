#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>
#include <stdlib.h>

typedef void (*FreeFn)(void* elem);
typedef void (*MapFn)(void* elem, void* aux);

typedef struct {
  void* mt;
  int elem_size;
  int rows;
  int cols;
  FreeFn free_fn;
  MapFn map_fn;
} Matrix;

void MatrixInit(Matrix* m, int elem_size, int rows, int cols, FreeFn free_fn);
void MatrixDestroy(Matrix* m);
int MatrixRows(Matrix* m);
int MatrixCols(Matrix* m);
void* MatrixGet(Matrix* m, int row, int col);
void MatrixSet(Matrix* m, int row, int col, void* elem);
void MatrixMap(Matrix* m, MapFn map_fn, void* aux);
void MatrixAddRow(Matrix* m);
void MatrixAddCol(Matrix* m);
void MatrixShiftRowsBy(Matrix* m, int num_rows);

#endif
