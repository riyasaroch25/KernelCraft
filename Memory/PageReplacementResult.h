#ifndef PAGE_REPLACEMENT_RESULT_H
#define PAGE_REPLACEMENT_RESULT_H

struct PageReplacementResult
{
    int pageFaults;
    int pageHits;
};

#endif