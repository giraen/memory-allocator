#ifndef ALLOC_H
#define ALLOC_H
#define HEAP_SIZE 1024
#include <stddef.h>
#include <unistd.h>
#include <stdio.h>

typedef struct mem_block {
    size_t size;
    struct mem_block *prev;
    struct mem_block *next;
} mem_block;

mem_block *init(size_t size);
void *memalloc(size_t size);
void memfree(void *memptr);

#endif