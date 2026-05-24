#ifndef MEM_H
#define MEM_H

#include <stddef.h>
#include <stdint.h>

// Header block prepended to every memory chunk in the heap ring
typedef struct mem_block {
    size_t size;             // Size of the data region following this header
    int is_free;             // 1 if this block is free to use, 0 if allocated
    struct mem_block* next;  // Pointer to the next block metadata header
} mem_block_t;

// Size of our block header metadata structure aligned safely to standard boundaries
#define BLOCK_HEADER_SIZE sizeof(mem_block_t)

// Core memory heap life-cycle functions
void mem_init(uint8_t* heap_start_address, size_t heap_total_size);
void* kmalloc(size_t size);
void kfree(void* ptr);

#endif
