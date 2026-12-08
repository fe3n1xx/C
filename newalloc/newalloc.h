#ifndef NEWALLOC_H
#define NEWALLOC_H

#include <stddef.h>

typedef struct block_header {
    size_t size;                 // Size of usable data block
    int is_free;                 // 1 if free, 0 if alloc
    struct block_header *next;   // Pointer to next block in the heap
} block_header_t;

void *memman(size_t amt);
void memfree(void *ptr);

#endif
