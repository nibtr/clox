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
  value_array constants;
} chunk;

// init_chunk inits the default value for chunk
void init_chunk(chunk *chunk);
// write_chunk append the byte to the chunk
void write_chunk(chunk *chunk, u8 byte);
// free_chunk frees the chunk memory and reinitializes the chunk
void free_chunk(chunk *chunk);
// add_constant add a new constant to the chunk
// returns the index where the constant was appended
int add_constant(chunk *chunk, value val);

#endif
