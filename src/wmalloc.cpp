#include "wmalloc.hpp"
#include "heap.hpp"
#include <cerrno>
#include <cstring>
#include <sys/mman.h>

void *wmalloc(size_t size) {
    size_t alloc_size;
    if (size < MIN_ALLOC_SZIE) {
        alloc_size = MIN_ALLOC_SZIE;
    } else if (size >= MAX_ALLOC_SIZE) {
        alloc_size = MAX_ALLOC_SIZE;
    } else {
        alloc_size = size;
    }

    node_t* dst = global_base;

    if (dst == nullptr) {
        if (!list_init(alloc_size)) { // initialize heap
            errno = ENOMEM; // set error
            return nullptr;
        }
    }

    if (!list_insert(alloc_size, dst)) { // insert at first fit
        errno = ENOMEM;
        return nullptr;
    }

    return dst;
}

void wfree(void* ptr) {
    char* start = reinterpret_cast<char*>(ptr) - sizeof(node_t);
    node_t* section_head = reinterpret_cast<node_t*>(start); // move from data start to the start of the section header
    if (!list_free(section_head)) {
        errno = ENOMEM;
    }
}

void* wrealloc(void* src_ptr, size_t size) {
    // If nullptr specified, simply treat as a basic wmalloc call
    if (src_ptr == nullptr) {
        return wmalloc(size);
    }

    // Allocate new differently sized memory for reallocation
    void* new_ptr = wmalloc(size);

    // Copy old data into new memory chunk, any extra values are garbage values
    std::memcpy(new_ptr, src_ptr, reinterpret_cast<node_t*>(src_ptr)->size);

    // Free old ptr chunk
    wfree(src_ptr);

    return new_ptr;
}

bool check_heap() {
    // TODO: implement
    return false;
}