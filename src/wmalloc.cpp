#include "wmalloc.hpp"
#include <sys/mman.h>

void *wmalloc(size_t size) {
    size_t n;
    if (size == 0) {
        n = MIN_ALLOC_SZIE;
    } else if (size >= MAX_ALLOC_SIZE) {
        n = MAX_ALLOC_SIZE;
    } else {
        n = size;
    }

    if (!global_base) {
        // use sbrk
        // set global_base
    } else if (n <= MAX_SMALL_ALLOC_SIZE) { // if allocation size <= 128KB (small allocation)
        // use sbrk
    } else { // if allocation size > 128KB (large allocation)
        // find free blocks
        // if 
        // use mmap
    }

    return nullptr;
}

void wfree(void* ptr) {

    // TODO: implement functionality

}

void* wrealloc(void* ptr, size_t new_size) {
    return nullptr;
}

bool check_heap() {

}