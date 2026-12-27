#ifndef clox_debug_h
#define clox_debug_h

#include "chunk.h"

// disassemble_chunk disassembles all of the instructions in the entire chunk
void disassemble_chunk(chunk *chunk, const char *name);
// disassemble_instruction disassembles the instruction at the given offset
// and returns the offset of the next instruction
int disassemble_instruction(chunk *chunk, int offset);

#endif
