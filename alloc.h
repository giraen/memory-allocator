#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

#ifndef ALLOC_H
#define ALLOC_H
#define CHUNK_SZ 64

typedef union Chunk Chunk;
union Chunk {
    Chunk* next;
    char arr[CHUNK_SZ];
};

typedef struct ArrayStart ArrayStart;
struct ArrayStart {
    Chunk* arr;
    ArrayStart* next;
};

typedef struct Pool Pool;
struct Pool {
    Chunk* free_chunk;
    ArrayStart* array_starts;
};

#endif