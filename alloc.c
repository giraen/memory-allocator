#include "alloc.h"

Pool* pool_new(size_t pool_sz) {
    Pool* pool = malloc(sizeof(Pool));
    
    // Guard in case we got no size
    if (pool == NULL) {
        return NULL;
    }

    Chunk* arr = pool->free_chunk = malloc(pool_sz * sizeof(Chunk));

    // If allocation for the chunk arr failed, then free the pool addr
    // and return null
    if (arr == NULL) {
        free(pool);
        return NULL;
    }

    // Create linked list of free chunks
    for (size_t i = 0; i < pool_sz - 1; i++) {
        arr[i].next = &arr[i + 1];
    }
    // Reassign the pointer of the last chunk as null
    arr[pool_sz - 1].next = NULL;

    pool->array_starts = malloc(sizeof(ArrayStart));
    if (pool->array_starts == NULL) {
        free(arr);
        free(pool);
        return NULL;
    }

    pool->array_starts->next = NULL;
    pool->array_starts->arr = arr;

    return pool;
}

void* pool_alloc(Pool* pool) {
    if (pool == NULL || pool->free_chunk == NULL) {
        return NULL;
    }

    // Get a pointer to the start of the free chunks linked list
    // then re-point that pointer of free chunk to the next one
    Chunk* result = pool->free_chunk;
    pool->free_chunk = pool->free_chunk->next;
    return result;
}

bool pool_expand (Pool* pool, size_t extra_sz) {
    if (pool == NULL || extra_sz == 0) {
        return false;
    }

    Chunk* extra_arr = malloc(extra_sz * sizeof(Chunk));
    if (extra_arr == NULL) {
        return false;
    }

    for (size_t i = 0; i < extra_sz - 1; i++) {
        extra_arr[i].next = &extra_arr[i + 1];
    }
    extra_arr[extra_sz - 1].next = pool->free_chunk;

    ArrayStart* array_start = malloc(sizeof(ArrayStart));
    if (pool->array_starts == NULL) {
        free(extra_arr);
        return false;
    }

    array_start->arr = extra_arr;
    array_start->next = pool->array_starts;
    pool->array_starts = array_start;

    return true;
}

void free_pool (Pool* pool, void* used_mem_ptr) {
    if (pool == NULL || used_mem_ptr == NULL) {
        return;
    }

    // The used_mem_ptr is the user wants to be freed
    // Then, reassign its ->next to the first element of free chunks linked list
    // Then the pool's starting free chunk should be pointing to the address of freed_mem
    // since it is now the first element of free chunks
    Chunk* freed_mem = used_mem_ptr;
    freed_mem->next = pool->free_chunk;
    pool->free_chunk = freed_mem;
}

void pool_destroy (Pool* pool) {
    if (pool == NULL) {
        return;
    }

    ArrayStart* array_start = pool->array_starts;
    while (array_start != NULL) {
        ArrayStart* next = array_start->next;
        free(array_start->arr);
        free(array_start);
        array_start = next;
    }
    free(pool);
}