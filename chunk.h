#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"

typedef enum {
  OP_CONSTANT,
  OP_RETURN,
} op_code;

typedef struct {
  u32 count;
  u32 capacity;
  u8 *code;
  u32 *lines;
  value_array constants;
} chunk;

// Initialize the default value for chunk
void init_chunk(chunk *chunk);
// Append the byte to the chunk
void write_chunk(chunk *chunk, u8 byte, u32 line);
// Free the chunk memory and reinitializes the chunk
void free_chunk(chunk *chunk);
// Add a new constant to the chunk and returns the index where the constant was
// appended
int add_constant(chunk *chunk, value val);

#endif
