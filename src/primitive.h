#ifndef _PRIMITIVE_H
#define _PRIMITIVE_H

#include "common.h"
#include <libgte.h>

typedef struct UV_i8 {
	char u;
	char v;
} UV_i8;

#define poly_set_uv3_i8(poly, uvs) setUV3(poly, (uvs)[0].u, (uvs)[0].v, (uvs)[1].u, (uvs)[1].v, (uvs)[2].u, (uvs)[2].v)
#define poly_set_uv4_i8(poly, uvs) setUV4(poly, (uvs)[0].u, (uvs)[0].v, (uvs)[1].u, (uvs)[1].v, (uvs)[2].u, (uvs)[2].v, (uvs)[3].u, (uvs)[3].v)

#define poly_set_rgb_0(poly, color) setRGB0(poly, (color).r, (color).g, (color).b)

#define poly_set_rgb_012(poly, colors) do {\
	setRGB0(poly, (colors)[0].r, (colors)[0].g, (colors)[0].b);\
	setRGB1(poly, (colors)[1].r, (colors)[1].g, (colors)[1].b);\
	setRGB2(poly, (colors)[2].r, (colors)[2].g, (colors)[2].b);\
} while(0)

#define poly_set_rgb_0123(poly, colors) do {\
	setRGB0(poly, (colors)[0].r, (colors)[0].g, (colors)[0].b);\
	setRGB1(poly, (colors)[1].r, (colors)[1].g, (colors)[1].b);\
	setRGB2(poly, (colors)[2].r, (colors)[2].g, (colors)[2].b);\
	setRGB3(poly, (colors)[3].r, (colors)[3].g, (colors)[3].b);\
} while(0)

typedef struct UV_16 {
	short u;
	short v;
} UV_i16;

static inline UV_i16 uv_i16_get_midpoint(UV_i16 a, UV_i16 b)
{
	return (UV_i16){ .u = (a.u + b.u) >> 1, .v = (a.v + b.v) >> 1 };
}

#define PRI_UV "(u: %d, v: %d)"
#define FMT_UV(uv) (uv).u, (uv).v
#define PRI_4_UV "[4]UV{ 0: " PRI_UV ", 1: " PRI_UV ", 2: " PRI_UV ", 3: " PRI_UV " }"
#define FMT_4_UV(uvs) FMT_UV((uvs)[0]), FMT_UV((uvs)[1]), FMT_UV((uvs)[2]), FMT_UV((uvs)[3])

// NOTE: This should be the exact same as RECT from <libgpu.h>
typedef struct Rect_i16 {
	short x, y;
	short w, h;
} Rect_i16;

#define PRI_Rect "(x: %d, y: %d, w: %d, h: %d)"
#define FMT_Rect(rect) (rect).x, (rect).y, (rect).w, (rect).h

typedef enum {
	PRIMITIVE_FLAG_SINGLE_SIDED = BIT(0),
	PRIMITIVE_FLAG_SHIP_ENGINE = BIT(1),
	PRIMITIVE_FLAG_TRASLUCENT = BIT(2),

	PRIMITIVE_FLAG_FORCE_SHORT_SIZE = BIT(16 - 1),
} __attribute__((__packed__)) Primitive_Flags;

STATIC_ASSERT(sizeof(Primitive_Flags) == sizeof(short), primitive_flags_has_expected_size);

typedef enum {
	PRIMITIVE_KIND_NONE = 0,
	PRIMITIVE_KIND_FLAT_SHADED_TRIANGLE,
	PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_TRIANGLE,
	PRIMITIVE_KIND_FLAT_SHADED_QUAD,
	PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_QUAD,
	PRIMITIVE_KIND_GORAUD_SHADED_TRIANGLE,
	PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_TRIANGLE,
	PRIMITIVE_KIND_GORAUD_SHADED_QUAD,
	PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_QUAD,
	PRIMITIVE_KIND_FLAT_SHADED_LINE_ARRAY,
	PRIMITIVE_KIND_T_SPRITE,
	PRIMITIVE_KIND_B_SPRITE,
	PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TRIANGLE,
	PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_TRIANGLE,
	PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_QUAD,
	PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_QUAD,
	PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TRIANGLE,
	PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_TRIANGLE,
	PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_QUAD,
	PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_QUAD,
	PRIMITIVE_KIND_SPLINE,
	PRIMITIVE_KIND_INFINITE_LIGHT,
	PRIMITIVE_KIND_POINT_LIGHT,
	PRIMITIVE_KIND_SPOT_LIGHT,

	PRIMITIVE_KIND_COUNT = PRIMITIVE_KIND_SPOT_LIGHT,
	PRIMITIVE_KIND_FORCE_SHORT_SIZE = BIT(16 - 1),
} __attribute__((__packed__)) Primitive_Kind;

STATIC_ASSERT(sizeof(Primitive_Kind) == sizeof(short), primitive_kind_has_expected_size);

typedef struct Flat_Shaded_Triangle {
	short coords_indices[3];
	short pad1;
	CVECTOR color;
} Flat_Shaded_Triangle;

typedef struct Flat_Shaded_Textured_Triangle {
	short coords_indices[3];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[3];
	short pad1;
	CVECTOR color;
} Flat_Shaded_Textured_Triangle;

typedef struct Flat_Shaded_Quad {
	short coords_indices[4];
	CVECTOR color;
} Flat_Shaded_Quad;

typedef struct Flat_Shaded_Textured_Quad {
	short coords_indices[4];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[4];
	short pad1;
	CVECTOR color;
} Flat_Shaded_Textured_Quad;

typedef struct Goraud_Shaded_Triangle {
	short coords_indices[3];
	short pad1;
	CVECTOR colors[3];
} Goraud_Shaded_Triangle;

typedef struct Goraud_Shaded_Textured_Triangle {
	short coords_indices[3];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[3];
	short pad1;
	CVECTOR colors[3];
} Goraud_Shaded_Textured_Triangle;

typedef struct Goraud_Shaded_Quad {
	short coords_indices[4];
	CVECTOR colors[4];
} Goraud_Shaded_Quad;

typedef struct Goraud_Shaded_Textured_Quad {
	short coords_indices[4];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[4];
	short pad1;
	CVECTOR colors[4];
} Goraud_Shaded_Textured_Quad;

typedef struct Light_Sourced_Flat_Shaded_Triangle {
	short coords_indices[3];
	short normal_index;
	CVECTOR color;
} Light_Sourced_Flat_Shaded_Triangle;

typedef struct Light_Sourced_Flat_Shaded_Textured_Triangle {
	short coords_indices[3];
	short normal_index;
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[3];
	CVECTOR color;
} Light_Sourced_Flat_Shaded_Textured_Triangle;

typedef struct Light_Sourced_Flat_Shaded_Quad {
	short coords_indices[4];
	short normal_index;
	short pad1;
	CVECTOR color;
} Light_Sourced_Flat_Shaded_Quad;

typedef struct Light_Sourced_Flat_Shaded_Textured_Quad {
	short coords_indices[4];
	short normal_index;
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[4];
	CVECTOR color;
} Light_Sourced_Flat_Shaded_Textured_Quad;

typedef struct Light_Sourced_Goraud_Shaded_Triangle {
	short coords_indices[3];
	short normals_indices[3];
	CVECTOR colors[3];
} Light_Sourced_Goraud_Shaded_Triangle;

typedef struct Light_Sourced_Goraud_Shaded_Textured_Triangle {
	short coords_indices[3];
	short normals_indices[3];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[3];
	CVECTOR colors[3];
} Light_Sourced_Goraud_Shaded_Textured_Triangle;

typedef struct Light_Sourced_Goraud_Shaded_Quad {
	short coords_indices[4];
	short normals_indices[4];
	CVECTOR colors[4];
} Light_Sourced_Goraud_Shaded_Quad;

typedef struct Light_Sourced_Goraud_Shaded_Textured_Quad {
	short coords_indices[4];
	short normals_indices[4];
	short texture_index;
	short clut;
	short tpage;
	UV_i8 uvs[4];
	short pad1;
	CVECTOR colors[4];
} Light_Sourced_Goraud_Shaded_Textured_Quad;

typedef struct Flat_Shaded_Line {
	// u_long *tag; // NOTE(anto): I don't need this field used by the original wipeout.
	CVECTOR color;
	DVECTOR xy0;
	DVECTOR xy1;
} Flat_Shaded_Line;

typedef struct Flat_Shaded_Line_Array {
	Flat_Shaded_Line *lines; // NOTE(anto): The original wipeout code double buffered this array, which I don't need to.
	short line_count;
} Flat_Shaded_Line_Array;

typedef struct Sprite {
	short coord;
	short width;
	short height;
	short texture_index;
	CVECTOR color;
} Sprite;

typedef struct Spline {
	SVECTOR control1;
	SVECTOR position;
	SVECTOR control2;
	CVECTOR color;
} Spline;

typedef struct Point_Light {
	VECTOR position;
	CVECTOR color;
	short start_falloff;
	short end_falloff;
} Point_Light;

typedef struct Spot_Light {
	VECTOR position;
	SVECTOR direction;
	CVECTOR color;
	short start_falloff;
	short end_falloff;
	short cone_angle;
	short spread_angle;
} Spot_Light;

typedef struct Infinite_Light {
	SVECTOR direction;
	CVECTOR color;
} Infinite_Light;

typedef union {
	void *opaque;
	Flat_Shaded_Triangle *flat_shaded_triangle;
	Flat_Shaded_Textured_Triangle *flat_shaded_textured_triangle;
	Flat_Shaded_Quad *flat_shaded_quad;
	Flat_Shaded_Textured_Quad *flat_shaded_textured_quad;
	Goraud_Shaded_Triangle *goraud_shaded_triangle;
	Goraud_Shaded_Textured_Triangle *goraud_shaded_textured_triangle;
	Goraud_Shaded_Quad *goraud_shaded_quad;
	Goraud_Shaded_Textured_Quad *goraud_shaded_textured_quad;
	Flat_Shaded_Line_Array *flat_shaded_line_array;
	Sprite *sprite;
	Spline *spline;
	Point_Light *point_light;
	Spot_Light *spot_light;
	Infinite_Light *infinite_light;
	Light_Sourced_Flat_Shaded_Triangle *light_sourced_flat_shaded_triangle;
	Light_Sourced_Flat_Shaded_Textured_Triangle *light_sourced_flat_shaded_textured_triangle;
	Light_Sourced_Flat_Shaded_Quad *light_sourced_flat_shaded_quad;
	Light_Sourced_Flat_Shaded_Textured_Quad *light_sourced_flat_shaded_textured_quad;
	Light_Sourced_Goraud_Shaded_Triangle *light_sourced_goraud_shaded_triangle;
	Light_Sourced_Goraud_Shaded_Textured_Triangle *light_sourced_goraud_shaded_textured_triangle;
	Light_Sourced_Goraud_Shaded_Quad *light_sourced_goraud_shaded_quad;
	Light_Sourced_Goraud_Shaded_Textured_Quad *light_sourced_goraud_shaded_textured_quad;
} Primitive_Data_Ptr;

typedef struct Primitive {
	Primitive_Kind kind;
	Primitive_Flags flags;
	Primitive_Data_Ptr data;
} Primitive;

struct Texture_Array;
void primitive_load_from_prm_file_bytes(Primitive *restrict primitive, struct Texture_Array textures, u_char *restrict file_bytes, u_long *restrict byte_index);
void primitive_render(const Primitive *restrict primitive, const SVECTOR *restrict vertices);

#endif //  _PRIMITIVE_H
