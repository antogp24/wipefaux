#ifndef UTILS_H
#define UTILS_H

#include <sys/types.h>
#include <libgte.h>

void *read_entire_file(const char *filename, u_long *bytes_read);

static inline char read_char(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	return p_bytes[(*p_byte_index)++];
}

static inline short read_short_le(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	u_short value = 0;
	value |= p_bytes[(*p_byte_index)++] << 0;
	value |= p_bytes[(*p_byte_index)++] << 8;
	return (short) value;
}

static inline short read_short_be(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	u_short value = 0;
	value |= p_bytes[(*p_byte_index)++] << 8;
	value |= p_bytes[(*p_byte_index)++] << 0;
	return (short) value;
}

static inline long read_long_le(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	u_long value = 0;
	value |= p_bytes[(*p_byte_index)++] <<  0;
	value |= p_bytes[(*p_byte_index)++] <<  8;
	value |= p_bytes[(*p_byte_index)++] << 16;
	value |= p_bytes[(*p_byte_index)++] << 24;
	return (long) value;
}

static inline long read_long_be(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	u_long value = 0;
	value |= p_bytes[(*p_byte_index)++] << 24;
	value |= p_bytes[(*p_byte_index)++] << 16;
	value |= p_bytes[(*p_byte_index)++] <<  8;
	value |= p_bytes[(*p_byte_index)++] <<  0;
	return (long) value;
}

static inline CVECTOR read_color(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	CVECTOR result;
	result.r = read_char(p_bytes, p_byte_index);
	result.g = read_char(p_bytes, p_byte_index);
	result.b = read_char(p_bytes, p_byte_index);
	result.cd = read_char(p_bytes, p_byte_index);
	return result;
}

static inline SVECTOR read_svector_be(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	SVECTOR result;
	result.vx = read_short_be(p_bytes, p_byte_index);
	result.vy = read_short_be(p_bytes, p_byte_index);
	result.vz = read_short_be(p_bytes, p_byte_index);
	result.pad = read_short_be(p_bytes, p_byte_index);
	return result;
}

static inline SVECTOR read_svector_be_skip_pad(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	SVECTOR result;
	result.vx = read_short_be(p_bytes, p_byte_index);
	result.vy = read_short_be(p_bytes, p_byte_index);
	result.vz = read_short_be(p_bytes, p_byte_index);
	result.pad = 0;
	return result;
}

static inline VECTOR read_lvector_be(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	VECTOR result;
	result.vx = read_long_be(p_bytes, p_byte_index);
	result.vy = read_long_be(p_bytes, p_byte_index);
	result.vz = read_long_be(p_bytes, p_byte_index);
	result.pad = read_long_be(p_bytes, p_byte_index);
	return result;
}

static inline VECTOR read_lvector_be_skip_pad(const u_char *restrict p_bytes, u_long *restrict p_byte_index)
{
	VECTOR result;
	result.vx = read_long_be(p_bytes, p_byte_index);
	result.vy = read_long_be(p_bytes, p_byte_index);
	result.vz = read_long_be(p_bytes, p_byte_index);
	result.pad = 0;
	return result;
}

#endif
