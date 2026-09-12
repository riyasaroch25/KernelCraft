#ifndef OPTIMAL_H
#define OPTIMAL_H
#include "PageReplacementResult.h"

class Optimal
{
public:
    PageReplacementResult run(int pages[], int n, int frames);
};

#endif