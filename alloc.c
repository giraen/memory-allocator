#include "alloc.h"

Pool* pool_new(size_t pool_sz) {
    Pool* pool = malloc(sizeof(Pool));
    
    // Guard in case we got no size
    if (pool == NULL) {
        return NULL;
    }

    // Initialize the address to both chunk_arr and free_chunk
    // since they are initially free by default
    pool->chunk_arr = pool->free_chunk = malloc(pool_sz * sizeof(Chunk));

    // Allocate the chunks linked list based on the pool size
    for (size_t i = 0; i < pool_sz - 1; i++) {
        pool->chunk_arr[i].next = &pool->chunk_arr[i + 1];
    }
    // Reassign the last pointer to the next chunk as null
    pool->chunk_arr[pool_sz - 1].next = NULL;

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

    // Free the pointer to the first free chunk
    // then free the pointer to the pool
    free(pool->free_chunk);
    free(pool);
}