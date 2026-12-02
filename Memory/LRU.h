#ifndef LRU_H
#define LRU_H
#include "PageReplacementResult.h"

class LRU
{
public:
    PageReplacementResult run(int pages[], int n, int frames);
};

#endif