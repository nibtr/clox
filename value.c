#include "value.h"
#include "memory.h"

#include <stdio.h>

void init_value_array(value_array *array) {
  array->count = 0;
  array->capacity = 0;
  array->values = NULL;
}

void write_value_array(value_array *array, value val) {
  if (array->capacity < array->count + 1) {
    u32 old_capacity = array->capacity;
    array->capacity = GROW_CAPACITY(old_capacity);
    array->values =
        GROW_ARRAY(value, array->values, old_capacity, array->capacity);
  }

  array->values[array->count] = val;
  array->count++;
}

void free_value_array(value_array *array) {
  FREE_ARRAY(value, array->values, array->capacity);
  init_value_array(array);
}

void print_value(value val) { printf("%g", val); }
