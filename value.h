#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef double value;

typedef struct {
  u32 capacity;
  u32 count;
  value *values;
} value_array;

void init_value_array(value_array *array);
void write_value_array(value_array *array, value value);
void free_value_array(value_array *array);
void print_value(value val);

#endif
