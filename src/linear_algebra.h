#include "common.h"
#include <libgte.h>
#include <limits.h>
#include <sys/types.h>

#define PRI_MATRIX "Matrix{ .m = { [%d, %d, %d], [%d, %d, %d], [%d, %d, %d] }, .t = {%d, %d, %d} }"
#define FMT_MATRIX(matrix)\
	(matrix).m[0][0], (matrix).m[0][1], (matrix).m[0][2],\
	(matrix).m[1][0], (matrix).m[1][1], (matrix).m[1][2],\
	(matrix).m[2][0], (matrix).m[2][1], (matrix).m[2][2],\
	(matrix).t[0], (matrix).t[1], (matrix).t[2]

#define PRI_VECTOR "(%ld, %ld, %ld)"
#define PRI_SVECTOR "(%d, %d, %d)"
#define FMT_VECTOR(v) (v).vx, (v).vy, (v).vz

static inline long clamp_16_bit(long value)
{
	if (value > SHRT_MAX) return SHRT_MAX;
	if (value < SHRT_MIN) return SHRT_MIN;
	return value;
}

static inline VECTOR vector_negate(VECTOR v)
{
	const VECTOR result = {
		.vx = -v.vx,
		.vy = -v.vy,
		.vz = -v.vz,
	};
	return result;
}

static inline VECTOR vector_subtract(VECTOR a, VECTOR b)
{
	const VECTOR result = {
		.vx = a.vx - b.vx,
		.vy = a.vy - b.vy,
		.vz = a.vz - b.vz,
	};
	return result;
}

static inline VECTOR vector_cross(const VECTOR *restrict a, const VECTOR *restrict b)
{
	VECTOR result;
	OuterProduct12((VECTOR*)a, (VECTOR*)b, &result);
	return result;
}

static inline long vector_length_squared(VECTOR v)
{
	return POW2(v.vx) + POW2(v.vy) + POW2(v.vz);
}

static inline long vector_length(VECTOR v)
{
	return SquareRoot12(POW2(v.vx) + POW2(v.vy) + POW2(v.vz));
}

static inline VECTOR vector_normalized(const VECTOR *v)
{
	VECTOR result;
	VectorNormal((VECTOR*)v, &result);
	return result;
}

static inline VECTOR vector_clamp_16_bit(VECTOR v)
{
	return (VECTOR){ .vx = clamp_16_bit(v.vx), .vy = clamp_16_bit(v.vy), .vz = clamp_16_bit(v.vz) };
}

static inline SVECTOR svector_from_vector(VECTOR v)
{
	return (SVECTOR){ .vx = v.vx, .vy = v.vy, .vz = v.vz };
}

static inline SVECTOR svector_get_midpoint(SVECTOR a, SVECTOR b)
{
	return (SVECTOR){ .vx = (a.vx + b.vx) >> 1, .vy = (a.vy + b.vy) >> 1, .vz = (a.vz + b.vz) >> 1 };
}
