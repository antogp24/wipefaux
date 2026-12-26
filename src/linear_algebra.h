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
#define fp12_pow2(a) (((a) * (a)) >> 12)

#define clamped_increment(dest, increment, max) ((dest) = MIN((dest) + (increment), (max)))
#define clamped_decrement(dest, decrement, min) ((dest) = MAX((dest) - (decrement), (min)))

typedef struct Rotation_i16 {
	short yaw;
	short pitch;
	short roll;
} Rotation_i16;

static inline void get_rotation_basis(VECTOR *restrict right, VECTOR *restrict up, VECTOR *restrict forward, Rotation_i16 rotation)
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

#define vector_negate(v) ({\
	__auto_type vector = (v);\
	(typeof(vector)) {\
		.vx = -vector.vx,\
		.vy = -vector.vy,\
		.vz = -vector.vz,\
	};\
})

#define vector_scale(v, scalar) ({\
	__auto_type vector = (v);\
	__auto_type s = (scalar);\
	(typeof(vector)) {\
		.vx = vector.vx * s,\
		.vy = vector.vy * s,\
		.vz = vector.vz * s,\
	};\
})

#define vector_scale_fp12(v, scalar) ({\
	__auto_type vector = (v);\
	__auto_type s = (scalar);\
	(typeof(vector)) {\
		.vx = fp12_mul(vector.vx, s),\
		.vy = fp12_mul(vector.vy, s),\
		.vz = fp12_mul(vector.vz, s),\
	};\
})

#define vector_div_scalar(v, scalar) ({\
	__auto_type vector = (v);\
	__auto_type s = (scalar);\
	(typeof(vector)) {\
		.vx = vector.vx / s,\
		.vy = vector.vy / s,\
		.vz = vector.vz / s,\
	};\
})

#define vector_shr(v, shr) ({\
	__auto_type vector = (v);\
	__auto_type s = (shr);\
	(typeof(vector)) {\
		.vx = vector.vx >> s,\
		.vy = vector.vy >> s,\
		.vz = vector.vz >> s,\
	};\
})

#define vector_add(v1, v2) ({\
	__auto_type a = (v1);\
	__auto_type b = (v2);\
	(typeof(v1)) {\
		.vx = a.vx + b.vx,\
		.vy = a.vy + b.vy,\
		.vz = a.vz + b.vz,\
	};\
})

#define vector_add_eq(dest, src) ({\
	__auto_type source = (src);\
	(dest).vx += source.vx;\
	(dest).vy += source.vy;\
	(dest).vz += source.vz;\
})

#define vector_sub(v1, v2) ({\
	__auto_type a = (v1);\
	__auto_type b = (v2);\
	(typeof(v1)) {\
		.vx = a.vx - b.vx,\
		.vy = a.vy - b.vy,\
		.vz = a.vz - b.vz,\
	};\
})

#define vector_sub_eq(dest, src) ({\
	__auto_type source = (src);\
	(dest).vx -= source.vx;\
	(dest).vy -= source.vy;\
	(dest).vz -= source.vz;\
})

#define vector_pow2(v) ({\
	__auto_type vector = (v);\
	(typeof(vector)) {\
		.vx = POW2(vector.vx),\
		.vy = POW2(vector.vy),\
		.vz = POW2(vector.vz),\
	};\
})

#define vector_pow2_fp12(v) ({\
	__auto_type vector = (v);\
	(typeof(vector)) {\
		.vx = fp12_pow2(vector.vx),\
		.vy = fp12_pow2(vector.vy),\
		.vz = fp12_pow2(vector.vz),\
	};\
})

#define vector_length_squared(v) ({\
	__auto_type vector = (v);\
	POW2(vector.vx) + POW2(vector.vy) + POW2(vector.vz);\
})

#define vector_length(v) ({\
	long lsq = vector_length_squared(v);\
	SquareRoot0(lsq);\
})

#define vector_length_fp12(v) ({\
	long lsq = vector_length_squared(v);\
	SquareRoot12(lsq);\
})

#define vector_get_midpoint(v1, v2) ({\
	__auto_type a = (v1);\
	__auto_type b = (v2);\
	(typeof(v1)) {\
		.vx = (a.vx + b.vx) >> 1,\
		.vy = (a.vy + b.vy) >> 1,\
		.vz = (a.vz + b.vz) >> 1,\
	};\
})

#define vector_dot(v1, v2) ({\
	__auto_type a = (v1);\
	__auto_type b = (v2);\
	(a.vx * b.vx) + (a.vy * b.vy) + (a.vz * b.vz);\
})

#define vector_dot_fp12(v1, v2) ({\
	__auto_type a = (v1);\
	__auto_type b = (v2);\
	fp12_mul(a.vx, b.vx) + fp12_mul(a.vy, b.vy) + fp12_mul(a.vz, b.vz);\
})

static inline VECTOR vector_cross(VECTOR a, VECTOR b)
{
	VECTOR result;
	OuterProduct12(&a, &b, &result);
	return result;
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
	ASSERT(v.vx == clamp_16_bit(v.vx) && v.vy == clamp_16_bit(v.vy) && v.vz == clamp_16_bit(v.vz));
	return (SVECTOR){ .vx = v.vx, .vy = v.vy, .vz = v.vz };
}

static inline VECTOR vector_from_svector(SVECTOR v)
{
	return (VECTOR){ .vx = v.vx, .vy = v.vy, .vz = v.vz };
}

#endif // #ifndef _LINEAR_ALGEBRA_H
