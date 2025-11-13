#include <stddef.h>
#include <stdlib.h>

#ifndef ALLOC_H
#define ALLOC_H
#define CHUNK_SZ 64

typedef union Chunk Chunk;
union Chunk {
    Chunk* next;
    char arr[CHUNK_SZ];
};

typedef struct Pool Pool;
struct Pool {
    Chunk* free_chunk;
    Chunk* chunk_arr;
};

#endif