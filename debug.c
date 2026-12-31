#include "debug.h"
#include "chunk.h"
#include "value.h"
#include <stdio.h>

// Print every instruction in `chunk`, preceded by a "== name ==" header.
void disassemble_chunk(chunk *chunk, const char *name) {
  printf("== %s ==\n", name);

  for (u32 offset = 0; offset < chunk->count;) {
    offset = disassemble_instruction(chunk, offset);
  }
}

// Print a one-byte instruction (no operands). Returns the next offset.
static int simple_instruction(const char *name, int offset) {
  printf("%s\n", name);
  return offset + 1;
}

// Print a two-byte instruction: opcode plus a constant-pool index.
// Shows the index and the constant's value. Returns the next offset.
static int constant_instruction(const char *name, chunk *chunk, int offset) {
  // offset is the index of the constant opcode
  // actual constant value is at offset+1
  u8 constant = chunk->code[offset + 1];
  printf("%-16s %4d", name, constant);
  print_value(chunk->constants.values[constant]);
  printf("\n");

  return offset + 2; // since the actual constant value is at offset+1
}

// Print the instruction at `offset` and return the offset of the next one.
// Unknown opcodes are reported and skipped by one byte.
int disassemble_instruction(chunk *chunk, int offset) {
  printf("%04d ", offset);
  u8 instruction = chunk->code[offset];

  switch (instruction) {
  case OP_CONSTANT:
    return constant_instruction("OP_CONSTANT", chunk, offset);
  case OP_RETURN:
    return simple_instruction("OP_RETURN", offset);
  default:
    printf("Unknown opcode %d\n", instruction);
    return offset + 1;
  }
}
