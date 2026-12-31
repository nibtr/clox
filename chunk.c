#include "chunk.h"
#include "memory.h"
#include "value.h"

#include <stdlib.h>

void init_chunk(chunk *chunk) {
  chunk->capacity = 0;
  chunk->count = 0;
  chunk->code = NULL;
  chunk->lines = NULL;
  init_value_array(&chunk->constants);
}

void write_chunk(chunk *chunk, u8 byte, u32 line) {
  // if not enough capacity, reallocate
  if (chunk->capacity < chunk->count + 1) {
    u32 old_capacity = chunk->capacity;
    chunk->capacity = GROW_CAPACITY(old_capacity);
    chunk->code = GROW_ARRAY(u8, chunk->code, old_capacity, chunk->capacity);
    chunk->lines = GROW_ARRAY(u32, chunk->lines, old_capacity, chunk->capacity);
  }

  chunk->code[chunk->count] = byte;
  chunk->lines[chunk->count] = line;
  chunk->count++;
}

void free_chunk(chunk *chunk) {
  FREE_ARRAY(u8, chunk->code, chunk->capacity);
  FREE_ARRAY(u32, chunk->lines, chunk->capacity);
  free_value_array(&chunk->constants);
  init_chunk(chunk);
}

int add_constant(chunk *chunk, value val) {
  write_value_array(&chunk->constants, val);
  return chunk->constants.count - 1;
}
