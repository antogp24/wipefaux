#ifndef _COMMON_H
#define _COMMON_H

#include <sys/types.h>
#include <stdbool.h>
#include <stdio.h>

#define STATIC_ASSERT(condition, name) typedef char static_assertion_##name[(condition) ? 1 : -1]

#ifndef NDEBUG
	#define ASSERT(condition) ({\
		if (!(condition)) {\
			printf("%s:%d:0: [ERROR]: Assertion failed: %s\n", __FILE__, __LINE__, #condition);\
			__builtin_trap();\
			*(volatile char *)0 = 69;\
		}\
	})
#else
	#define ASSERT(condition)
#endif

#define UNREACHABLE() ASSERT(!"Reached unreachable path.")
#define TODO(message) ASSERT(!("TODO: " #message " is not implemented yet."))

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

#define BIT(n) (1 << (n))
#define POW2(value) ((value) * (value))
#define SWAP(a, b) do { typeof(a) temp = b; b = a; a = temp; } while(0)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define Slice(T) struct { T *items; u_long count; }
#define Slice_with_name(T, name) struct name { T *items; u_long count; }
#define slice_get(slice, index)     (ASSERT(0 <= (index) && (index) < (slice).count),  (slice).items[(index)])
#define slice_get_ptr(slice, index) (ASSERT(0 <= (index) && (index) < (slice).count), &(slice).items[(index)])

#endif // _COMMON_H
