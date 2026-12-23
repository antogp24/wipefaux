#ifndef _LINEAR_ALGEBRA_H
#define _LINEAR_ALGEBRA_H

#include "common.h"
#include "psyqtrig.h"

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

#define fp12_mul(a, b) (((a) * (b)) >> 12)
#define fp12_mul_3(a, b, c) (((((a) * (b)) >> 12) * (c)) >> 12)

typedef struct Rotation {
	short yaw;
	short pitch;
	short roll;
} Rotation;

static inline void get_rotation_basis(VECTOR *restrict right, VECTOR *restrict up, VECTOR *restrict forward, Rotation rotation)
{
	short cosx = psyq_rcos(rotation.pitch);
	short sinx = psyq_rsin(rotation.pitch);

	short cosy = psyq_rcos(rotation.yaw);
	short siny = psyq_rsin(rotation.yaw);

	short cosz = psyq_rcos(rotation.roll);
	short sinz = psyq_rsin(rotation.roll);

	right->vx = fp12_mul(cosy, cosz) + fp12_mul_3(sinx, siny, sinz);
	right->vy = fp12_mul(cosx, sinz);
	right->vz = fp12_mul(-siny, cosz) + fp12_mul_3(sinx, cosy, sinz);

	up->vx = fp12_mul(-cosy, sinz) + fp12_mul_3(sinx, siny, cosz);
	up->vy = fp12_mul(cosx, cosz);
	up->vz = fp12_mul(siny, sinz) + fp12_mul_3(sinx, cosy, cosz);

	forward->vx = fp12_mul(cosx, siny);
	forward->vy = -sinx;
	forward->vz = fp12_mul(cosx, cosy);
}

static inline MATRIX get_rotation_matrix_from_basis(VECTOR right, VECTOR up, VECTOR forward)
{
	return (MATRIX){
		.m = {
			{ right.vx, up.vx, forward.vx },
			{ right.vy, up.vy, forward.vy },
			{ right.vz, up.vz, forward.vz },
		},
		.t = {0, 0, 0},
	};
}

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

static inline VECTOR vector_scale(VECTOR v, long scalar)
{
	const VECTOR result = {
		.vx = v.vx * scalar,
		.vy = v.vy * scalar,
		.vz = v.vz * scalar,
	};
	return result;
}

static inline VECTOR vector_scale_fp12(VECTOR v, long scalar)
{
	const VECTOR result = {
		.vx = fp12_mul(v.vx, scalar),
		.vy = fp12_mul(v.vy, scalar),
		.vz = fp12_mul(v.vz, scalar),
	};
	return result;
}

static inline VECTOR vector_div_scalar(VECTOR v, long scalar)
{
	const VECTOR result = {
		.vx = v.vx / scalar,
		.vy = v.vy / scalar,
		.vz = v.vz / scalar,
	};
	return result;
}

static inline VECTOR vector_shr(VECTOR v, long shr)
{
	const VECTOR result = {
		.vx = v.vx >> shr,
		.vy = v.vy >> shr,
		.vz = v.vz >> shr,
	};
	return result;
}

static inline VECTOR vector_add(VECTOR a, VECTOR b)
{
	const VECTOR result = {
		.vx = a.vx + b.vx,
		.vy = a.vy + b.vy,
		.vz = a.vz + b.vz,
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

static inline VECTOR vector_cross(VECTOR a, VECTOR b)
{
	VECTOR result;
	OuterProduct12(&a, &b, &result);
	return result;
}

static inline long vector_length_squared(VECTOR v)
{
	return POW2(v.vx) + POW2(v.vy) + POW2(v.vz);
}

static inline long vector_length(VECTOR v)
{
	return SquareRoot0(POW2(v.vx) + POW2(v.vy) + POW2(v.vz));
}

static inline long vector_length_fp12(VECTOR v)
{
	return SquareRoot12(POW2(v.vx) + POW2(v.vy) + POW2(v.vz));
}

static inline VECTOR vector_normalized(VECTOR v)
{
	VECTOR result;
	VectorNormal(&v, &result);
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

#endif // #ifndef _LINEAR_ALGEBRA_H
