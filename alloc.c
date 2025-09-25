#include "alloc.h"

static mem_block *curr_mem_addr = NULL;

mem_block *init(size_t size) {
    // ask for memory with the size of struct for creating a linked list
    void *ptr = sbrk(sizeof(mem_block) + size);
    mem_block *block = ptr;
    block->size = size;

    if (curr_mem_addr != NULL) {
        block->prev = curr_mem_addr;
        curr_mem_addr->next = block;
    } else {
        block->prev = NULL;
    }
    block->next = NULL;
    
    return block;
}

void *memalloc(size_t size) {
    mem_block *mem_ptr = init(size);
    curr_mem_addr = mem_ptr;
    printf("ALLOC: %p - %p", mem_ptr, (mem_ptr + sizeof(*mem_ptr) + mem_ptr->size));
    printf("ALLOC: header size: %ld\n", sizeof(*mem_ptr));
    printf("ALLOC: allocated size: %ld\n", mem_ptr->size);
    printf("ALLOC: Addr payload at: %p\n", (mem_ptr + 1));
    return (void *)(mem_ptr + 1);
}

void *memrealloc(void *memptr, size_t size) {

}

void memfree(void *memptr) {

}