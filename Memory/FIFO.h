#ifndef FIFO_H
#define FIFO_H

#include "PageReplacementResult.h"

class FIFO
{
public:
    PageReplacementResult run(int pages[], int n, int frames);
};

#endif