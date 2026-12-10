#ifndef _COMMON_H
#define _COMMON_H

#include <sys/types.h>
#include <stdio.h>

#define STATIC_ASSERT(condition, name) typedef char static_assertion_##name[(condition) ? 1 : -1]

#ifndef NDEBUG
	#define ASSERT(condition)\
		if (!(condition)) {\
			printf("%s:%d:0: Assertion failed: %s", __FILE__, __LINE__, #condition);\
			__builtin_trap();\
			*(volatile char *)0 = 69;\
		}
#else
	#define ASSERT(condition)
#endif

#define UNREACHABLE() ASSERT(!"Reached unreachable path.")
#define TODO(message) ASSERT(!("TODO: " #message " is not implemented yet."))

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

#define BIT(n) (1 << (n))
#define POW2(value) ((value) * (value))

#endif // _COMMON_H
