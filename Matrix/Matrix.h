#ifndef MATRIX_H
#define MATRIX_H

typedef double** MatrixPtr;

MatrixPtr allocMatrix(int n);
void freeMatrix(MatrixPtr M, int n);
MatrixPtr addMatrix(MatrixPtr A, MatrixPtr B, int n);
MatrixPtr subMatrix(MatrixPtr A, MatrixPtr B, int n);
MatrixPtr multiplyIterative(MatrixPtr A, MatrixPtr B, int n);
MatrixPtr multiplyStrassen(MatrixPtr A, MatrixPtr B, int n);

#endif
