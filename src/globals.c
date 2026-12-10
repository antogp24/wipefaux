#include "globals.h"

u_long g_ordering_table[2][ORDERING_TABLE_LENGTH];
u_char g_primitive_buffer[2][PRIMITIVE_BUFFER_LENGTH];
u_char *g_next_primitive_ptr = 0;
u_short g_current_buffer_index = 0;
