#include "MATRIX.h"

MatrixPtr allocMatrix(int n) {
    MatrixPtr M = new double*[n];
    for (int i = 0; i < n; i++) {
        M[i] = new double[n];
        for (int j = 0; j < n; j++) M[i][j] = 0.0;
    }
    return M;
}

void freeMatrix(MatrixPtr M, int n) {
    if (M == nullptr) return;
    for (int i = 0; i < n; i++) delete[] M[i];
    delete[] M;
}

MatrixPtr addMatrix(MatrixPtr A, MatrixPtr B, int n) {
    MatrixPtr C = allocMatrix(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] + B[i][j];
    return C;
}

MatrixPtr subMatrix(MatrixPtr A, MatrixPtr B, int n) {
    MatrixPtr C = allocMatrix(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i][j] = A[i][j] - B[i][j];
    return C;
}

// Iterative: O(n^3)
MatrixPtr multiplyIterative(MatrixPtr A, MatrixPtr B, int n) {
    MatrixPtr C = allocMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            double aik = A[i][k];
            for (int j = 0; j < n; j++) C[i][j] += aik * B[k][j];
        }
    }
    return C;
}

// Recursive (Strassen): O(n^log2(7))
MatrixPtr multiplyStrassen(MatrixPtr A, MatrixPtr B, int n) {
    MatrixPtr C = allocMatrix(n);
    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int k = n / 2;
    MatrixPtr A11 = allocMatrix(k), A12 = allocMatrix(k), A21 = allocMatrix(k), A22 = allocMatrix(k);
    MatrixPtr B11 = allocMatrix(k), B12 = allocMatrix(k), B21 = allocMatrix(k), B22 = allocMatrix(k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];         A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];     A22[i][j] = A[i + k][j + k];
            B11[i][j] = B[i][j];         B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];     B22[i][j] = B[i + k][j + k];
        }
    }

    MatrixPtr sA1 = addMatrix(A11, A22, k), sB1 = addMatrix(B11, B22, k);
    MatrixPtr M1 = multiplyStrassen(sA1, sB1, k);

    MatrixPtr sA2 = addMatrix(A21, A22, k);
    MatrixPtr M2 = multiplyStrassen(sA2, B11, k);

    MatrixPtr sB3 = subMatrix(B12, B22, k);
    MatrixPtr M3 = multiplyStrassen(A11, sB3, k);

    MatrixPtr sB4 = subMatrix(B21, B11, k);
    MatrixPtr M4 = multiplyStrassen(A22, sB4, k);

    MatrixPtr sA5 = addMatrix(A11, A12, k);
    MatrixPtr M5 = multiplyStrassen(sA5, B22, k);

    MatrixPtr sA6 = subMatrix(A21, A11, k), sB6 = addMatrix(B11, B12, k);
    MatrixPtr M6 = multiplyStrassen(sA6, sB6, k);

    MatrixPtr sA7 = subMatrix(A12, A22, k), sB7 = addMatrix(B21, B22, k);
    MatrixPtr M7 = multiplyStrassen(sA7, sB7, k);

    MatrixPtr t1 = addMatrix(M1, M4, k), t2 = subMatrix(t1, M5, k), C11 = addMatrix(t2, M7, k);
    MatrixPtr C12 = addMatrix(M3, M5, k);
    MatrixPtr C21 = addMatrix(M2, M4, k);
    MatrixPtr t3 = addMatrix(M1, M3, k), t4 = subMatrix(t3, M2, k), C22 = addMatrix(t4, M6, k);

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];         C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];     C[i + k][j + k] = C22[i][j];
        }
    }

    freeMatrix(A11, k); freeMatrix(A12, k); freeMatrix(A21, k); freeMatrix(A22, k);
    freeMatrix(B11, k); freeMatrix(B12, k); freeMatrix(B21, k); freeMatrix(B22, k);
    freeMatrix(sA1, k); freeMatrix(sB1, k); freeMatrix(M1, k);
    freeMatrix(sA2, k); freeMatrix(M2, k);
    freeMatrix(sB3, k); freeMatrix(M3, k);
    freeMatrix(sB4, k); freeMatrix(M4, k);
    freeMatrix(sA5, k); freeMatrix(M5, k);
    freeMatrix(sA6, k); freeMatrix(sB6, k); freeMatrix(M6, k);
    freeMatrix(sA7, k); freeMatrix(sB7, k); freeMatrix(M7, k);
    freeMatrix(t1, k); freeMatrix(t2, k); freeMatrix(t3, k); freeMatrix(t4, k);
    freeMatrix(C11, k); freeMatrix(C12, k); freeMatrix(C21, k); freeMatrix(C22, k);
    return C;
}
