#include "chunk.h"
#include "memory.h"

#include <stdlib.h>

void init_chunk(chunk *chunk) {
  chunk->capacity = 0;
  chunk->count = 0;
  chunk->code = NULL;
}

void write_chunk(chunk *chunk, u8 byte) {
  // if not enough capacity, reallocate
  if (chunk->capacity < chunk->count + 1) {
    u32 old_capacity = chunk->capacity;
    chunk->capacity = GROW_CAPACITY(old_capacity);
    chunk->code = GROW_ARRAY(u8, chunk->code, old_capacity, chunk->capacity);
  }

  chunk->code[chunk->count] = byte;
  chunk->count++;
}

void free_chunk(chunk *chunk) {
  FREE_ARRAY(u8, chunk->code, chunk->capacity);
  init_chunk(chunk);
}
