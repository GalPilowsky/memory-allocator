#include "allocator.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static size_t align_up(size_t size){
    return (size + ALIGNMENT - 1) & ~(ALIGNMENT-1); // & 11110000
}

void alloc_init(Allocator *allocator){
    memset(allocator->heap, 0, HEAP_SIZE);
    BlockHeader *first_block = (BlockHeader*)&allocator->heap[0];

    first_block->next = NULL;
    first_block->is_free = 1;
    first_block->size = HEAP_SIZE - sizeof(BlockHeader);
    first_block->magic = MAGIC;
    allocator->head = first_block;
}

void* my_malloc(Allocator *allocator, size_t req_size){
    if (req_size == 0){
        snprintf(allocator->last_event, sizeof(allocator->last_event), "ALLOC IGNORED: requested 0 B");
        return NULL;   
    }

    size_t aligned_size = align_up(req_size);
    BlockHeader *curr = allocator->head;

    if(allocator->strategy == FIT_FIRST){
        while(curr != NULL && (curr->size < aligned_size || !curr->is_free)) curr = curr->next;
    }else{
        BlockHeader *best = NULL;

        while(curr != NULL){
            if(curr->size >= aligned_size && curr->is_free){
                if(best == NULL){
                    best = curr;
                }else if(curr->size < best->size){
                    best = curr;
                }
            }
            curr = curr->next;
        }
        curr = best; 
    }

    if(curr == NULL){
        snprintf(allocator->last_event, sizeof(allocator->last_event), "OUT OF MEMORY: no free block for %zu B", aligned_size);
        return NULL;
    }
    

    // check if split is possible
    int split = 0;
    if(curr->size >= aligned_size + sizeof(BlockHeader) + ALIGNMENT){
        //split
        BlockHeader *new_block = (BlockHeader*)((uint8_t*)(curr+1) + aligned_size);
        new_block->next = curr->next;
        new_block->size = curr->size - sizeof(BlockHeader) - aligned_size;
        new_block->magic = MAGIC;
        new_block->is_free = 1;

        curr->next = new_block;
        curr->size = aligned_size;
        split=1;
    }

    curr->is_free = 0;
    const char *strat = (allocator->strategy == FIT_FIRST) ? "First-Fit" : "Best-Fit";
    snprintf(allocator->last_event, sizeof(allocator->last_event),
             "Allocated %zu B (req %zu B, %s%s)",
             curr->size, req_size, strat, split ? ", split" : "");
    return (void*)(curr+1);
}

void my_free(Allocator *allocator, void *ptr){
    if(ptr == NULL) return;
    uint8_t *p = (uint8_t*)ptr;
    // bounds check
    if(p<(allocator->heap + sizeof(BlockHeader)) || p >= (allocator->heap + HEAP_SIZE)){
        strcpy(allocator->last_event, "INVALID FREE: pointer outside heap");
        return;
    }
    BlockHeader *block = ((BlockHeader*)ptr)-1;
    if(block->magic != MAGIC){
        strcpy(allocator->last_event, "CORRUPTION DETECTED: bad magic");
        return;
    }
    if(block->is_free){
        strcpy(allocator->last_event, "DOUBLE FREE BLOCKED");
        return;
    }
    block->is_free = 1;

    size_t freed_bytes = block->size;
    int merged = 0;
    // coalesce free blocks
    BlockHeader *curr = allocator->head;
    while(curr != NULL && curr->next != NULL){
        if(curr->is_free && curr->next->is_free){
            curr->next->magic = 0;
            curr->size += sizeof(BlockHeader) + curr->next->size;
            curr->next = curr->next->next;
            merged++;
        }else{
            curr=curr->next;
        }
    }
    snprintf(allocator->last_event, sizeof(allocator->last_event), "Freed %zuB (coalesced %d blocks)", freed_bytes, merged);
}

void switch_strategy(Allocator *allocator){
    if(allocator->strategy == FIT_BEST) {
        allocator->strategy = FIT_FIRST;
        return;
    }
    allocator->strategy = FIT_BEST;
}