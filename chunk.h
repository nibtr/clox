#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"

typedef enum {
  OP_RETURN,
} op_code;

typedef struct {
  u32 count;
  u32 capacity;
  u8 *code;
} chunk;

// init_chunk inits the default value for chunk
void init_chunk(chunk *chunk);
// write_chunk append the byte to the chunk
void write_chunk(chunk *chunk, u8 byte);
// free_chunk frees the chunk memory and reinitializes the chunk
void free_chunk(chunk *chunk);

#endif
