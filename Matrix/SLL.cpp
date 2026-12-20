#include "SLL.h"
using namespace std;

void createSLL(SLL &L) { L.first = nullptr; }

sll_address allocateSLL(BenchInfo x) {
    sll_address p = new sll_elmlist;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertLastSLL(SLL &L, sll_address p) {
    if (L.first == nullptr) L.first = p;
    else {
        sll_address cur = L.first;
        while (cur->next != nullptr) cur = cur->next;
        cur->next = p;
    }
}

void printBenchCSV(SLL L) {
    cout << "n,iter_ms,strassen_ms" << endl;
    sll_address cur = L.first;
    while (cur != nullptr) {
        cout << cur->info.n << "," << cur->info.iterMs << "," << cur->info.strassenMs << endl;
        cur = cur->next;
    }
}

void clearSLL(SLL &L) {
    while (L.first != nullptr) {
        sll_address p = L.first;
        L.first = L.first->next;
        delete p;
    }
}
