#include "alloc.h"

int mem_blocks_count;
header_mem *starting_header = NULL;

// initialize memory block (header + free memory)
void *init(int req_size) {
    void *ptr = sbrk(HEADER_SIZE + req_size);
    header_mem *header_ptr = ptr; 
    header_ptr->is_free = false;
    header_ptr->mem_size = req_size;
    header_ptr->next = NULL;
    return (header_ptr+1);
}

// return the pointer to the requested size of memory
void *mem_alloc(int req_size) {
    if (req_size <= 0) {
        return NULL;
    }

    // get the ptr to the memory (skipped header)
    void *req_memory_ptr = init(req_size);

    if ((mem_blocks_count == 0) && (starting_header == NULL)) {
        starting_header = ((header_mem *)req_memory_ptr)-1;
    } else {
        header_mem *next_block_ptr = starting_header->next;
        while (next_block_ptr->next != NULL) {
            next_block_ptr = next_block_ptr->next;
        }

        next_block_ptr->next = ((header_mem *)req_memory_ptr)-1;
    }

    ++mem_blocks_count;
    return req_memory_ptr;
}

// free the pointer to the memory
void free_mem(void *ptr) {
    if (!ptr) {
        return;
    }
    header_mem *mem_ptr = ((header_mem *)ptr)-1;
    mem_ptr->is_free = true;

    // if the memory block is the last
    // then remove the next ptr before the memory block
    header_mem *next_block = starting_header->next;
    for (int curr = 0; curr < mem_blocks_count; ++curr) {
        if (next_block->next == mem_ptr) {
            next_block->next = NULL;
            --mem_blocks_count;
            break;
        } else {
            next_block = next_block->next;
        }
    }
}

int main() {
    void *p1 = mem_alloc(32);
    void *p2 = mem_alloc(64);
    void *p3 = mem_alloc(128);

    printf("Allocated 3 blocks\n");

    free_mem(p2);   // free middle block
    free_mem(p1);   // free first block
    free_mem(p3);   // free last block

    printf("Freed all blocks\n\n");

    return 0;
}