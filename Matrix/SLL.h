#ifndef SLL_H
#define SLL_H

#include <iostream>

struct BenchInfo {
    int n;
    double iterMs;
    double strassenMs;
};

struct sll_elmlist;
typedef sll_elmlist* sll_address;

struct sll_elmlist {
    BenchInfo info;
    sll_address next;
};

struct SLL {
    sll_address first;
};

void createSLL(SLL &L);
sll_address allocateSLL(BenchInfo x);
void insertLastSLL(SLL &L, sll_address p);
void printBenchCSV(SLL L);
void clearSLL(SLL &L);

#endif
