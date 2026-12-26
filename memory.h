#ifndef clox_memory_h
#define clox_memory_h

#include "common.h"

#define GROW_CAPACITY(capacity) ((capacity) < 8 ? 8 : (capacity) * 2)

#define GROW_ARRAY(type, pointer, old_capacity, new_capacity)                  \
  (type *)reallocate(pointer, sizeof(type) * (old_capacity),                   \
                     sizeof(type) * (new_capacity))

#define FREE_ARRAY(type, pointer, old_len)                                     \
  reallocate(pointer, sizeof(type) * (old_len), 0)

// reallocate reallocates the memory pointed by pointer with the new_size
void *reallocate(void *pointer, usize old_size, usize new_size);

#endif
