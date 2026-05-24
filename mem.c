#include "mem.h"

static mem_block_t* heap_root_head = NULL;

// Sets up the initial block metadata spanning across the whole raw data arena
void mem_init(uint8_t* heap_start_address, size_t heap_total_size) {
    if (heap_total_size <= BLOCK_HEADER_SIZE) {
        return; // Area is too small to even store the root management header
    }

    // Place the first tracking header exactly at the start of the memory region
    heap_root_head = (mem_block_t*)heap_start_address;
    heap_root_head->size = heap_total_size - BLOCK_HEADER_SIZE;
    heap_root_head->is_free = 1;
    heap_root_head->next = NULL;
}

// Scans memory using a first-fit search and splits available spaces to minimize waste
void* kmalloc(size_t size) {
    if (size == 0 || heap_root_head == NULL) {
        return NULL;
    }

    mem_block_t* current = heap_root_head;
    
    // Scan the linked list for a free block that can fit the requested allocation size
    while (current != NULL) {
        if (current->is_free && current->size >= size) {
            
            // Check if block can be split: does it have room for another header + data?
            if (current->size >= (size + BLOCK_HEADER_SIZE + 4)) {
                // Calculate physical memory address offset where the new header begins
                uint8_t* current_byte_ptr = (uint8_t*)current;
                mem_block_t* new_split_block = (mem_block_t*)(current_byte_ptr + BLOCK_HEADER_SIZE + size);
                
                // Configure the new remaining slice block descriptor
                new_split_block->size = current->size - size - BLOCK_HEADER_SIZE;
                new_split_block->is_free = 1;
                new_split_block->next = current->next;
                
                // Shrink the current chosen block node down to requested allocation limit
                current->size = size;
                current->next = new_split_block;
            }
            
            current->is_free = 0; // Flip state flag to locked active status
            
            // Return pointing straight to the payload buffer area immediately following the header
            return (void*)((uint8_t*)current + BLOCK_HEADER_SIZE);
        }
        current = current->next;
    }
    
    return NULL; // Out of memory allocation capacity limit barrier hit
}

// Flags memory regions as free and automatically merges adjacent free blocks
void kfree(void* ptr) {
    if (ptr == NULL || heap_root_head == NULL) {
        return;
    }

    // Step backward from the user data pointer to find the block's management header
    mem_block_t* target_block = (mem_block_t*)((uint8_t*)ptr - BLOCK_HEADER_SIZE);
    target_block->is_free = 1;

    // Defragmentation Pass: Traverse heap and merge contiguous free blocks
    mem_block_t* current = heap_root_head;
    while (current != NULL && current->next != NULL) {
        if (current->is_free && current->next->is_free) {
            // Absorb adjacent node's size and skip its pointer node link out of the chain
            current->size += BLOCK_HEADER_SIZE + current->next->size;
            current->next = current->next->next;
            
            // Repeat inspection on current index in case the newly linked next block is also free
            continue; 
        }
        current = current->next;
    }
}
