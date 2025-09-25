#include <stddef.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#ifndef ALLOC_H
#define ALLOC_H
#define HEADER_SIZE sizeof(header_mem)

typedef struct header_mem {
    bool is_free;
    size_t mem_size;
    struct header_mem *next;
} header_mem;

#endif