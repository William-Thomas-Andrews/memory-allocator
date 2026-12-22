#pragma once
#include <cstddef>

#define MIN_ALLOC_SZIE 16
#define MAX_ALLOC_SIZE 1000000
#define MAX_SMALL_ALLOC_SIZE 128000

typedef struct __node_t {
    int              size;
    struct __node_t *next;
    int              free;
} node_t;

inline size_t global_base = 1;

void* wmalloc(size_t size);

void wfree(void* ptr);

void* wrealloc(void* ptr, size_t new_size);

// for debugging
bool check_heap();