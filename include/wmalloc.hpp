#pragma once

#include <cstddef>

void* wmalloc(size_t size);

void wfree(void* ptr);

void* wrealloc(void* ptr, size_t new_size);

// for debugging
bool check_heap();