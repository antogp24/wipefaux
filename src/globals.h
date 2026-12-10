#ifndef GLOBALS_H
#define GLOBALS_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#define ORDERING_TABLE_LENGTH   8192
#define PRIMITIVE_BUFFER_LENGTH 131072

extern u_long g_ordering_table[2][ORDERING_TABLE_LENGTH];      // Ordering table holding pointers to sorted primitives
extern u_char g_primitive_buffer[2][PRIMITIVE_BUFFER_LENGTH];  // Primitive buffer that holds the actual data for each primitive
extern u_char *g_next_primitive_ptr;                           // Pointer to the next primitive in the primitive buffer
extern u_short g_current_buffer_index;                         // Holds the current buffer number (0 or 1)

#endif
