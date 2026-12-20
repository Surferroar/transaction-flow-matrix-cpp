#include "MATRIX.h"
#include "SLL.h"
#include <chrono>
#include <iostream>
using namespace std;

int main() {
    int sizes[] = {2, 4, 8, 16, 32, 64};
    SLL logs;
    createSLL(logs);

    for (int idx = 0; idx < 6; idx++) {
        int n = sizes[idx];
        MatrixPtr A = allocMatrix(n);
        MatrixPtr B = allocMatrix(n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = (i == j) ? 1.0 : 0.25;
                B[i][j] = ((i + j) % 2 == 0) ? 1.0 : 0.5;
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        MatrixPtr C1 = multiplyIterative(A, B, n);
        auto t2 = chrono::high_resolution_clock::now();

        auto t3 = chrono::high_resolution_clock::now();
        MatrixPtr C2 = multiplyStrassen(A, B, n);
        auto t4 = chrono::high_resolution_clock::now();

        BenchInfo info;
        info.n = n;
        info.iterMs = chrono::duration<double, milli>(t2 - t1).count();
        info.strassenMs = chrono::duration<double, milli>(t4 - t3).count();
        insertLastSLL(logs, allocateSLL(info));

        freeMatrix(A, n);
        freeMatrix(B, n);
        freeMatrix(C1, n);
        freeMatrix(C2, n);
    }

    printBenchCSV(logs);
    clearSLL(logs);
    return 0;
}
