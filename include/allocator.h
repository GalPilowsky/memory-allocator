#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define HEAP_SIZE 1024
#define ALIGNMENT 16
#define MAGIC 0xDEADC0DE

typedef enum{
    FIT_FIRST,
    FIT_BEST
} FitStrategy;

typedef struct BlockHeader{
    struct BlockHeader *next;
    size_t size;
    int is_free;
    uint32_t magic;   
    uint32_t _pad;
} BlockHeader;

typedef struct{
    uint8_t heap[HEAP_SIZE];
    BlockHeader *head;
    FitStrategy strategy;
    char last_event[128];
} Allocator;

void alloc_init(Allocator *allocator);

void* my_malloc(Allocator *allocator, size_t req_size);

void my_free(Allocator *allocator, void *ptr);
void switch_strategy(Allocator *allocator);

#endif