#ifndef _TEXTURE_H
#define _TEXTURE_H

#include "primitive.h"

typedef enum {
	TEXTURE_KIND_CLUT_4_BIT  = 0x00,
	TEXTURE_KIND_CLUT_8_BIT  = 0x01,
	TEXTURE_KIND_TRUE_15_BIT = 0x10,
} Texture_Kind;

typedef enum {
	COLOR_MODE_CLUT_4_BIT  = 0,
	COLOR_MODE_CLUT_8_BIT  = 1,
	COLOR_MODE_CLUT_15_BIT = 2,
} Color_Mode;

typedef enum {
	TPAGE_NOT_TRANSLUCENT = 0,
	TPAGE_TRANSLUCENT     = 1,
} TPAGE_Translucency;

static inline short make_clut(int x, int y)
{
	return (y << 6) | x;
}

static inline short make_tpage(Color_Mode color_mode, TPAGE_Translucency translucency, int x, int y)
{
	return (color_mode << 7) | (translucency << 5) | ((x >> 6) + ((y & 0x100) >> 4));
}

#define TextureHOffset(x) ((x) & 0xFFC0)
#define TextureVOffset(y) ((y) & 0x100)
#define Tim_get_color_mode(tim) ((tim).flags & 0b111)

typedef struct Texture {
	short kind;
	short tpage;
	short clut;
	Rect_i16 clut_rect;
	Rect_i16 texture_rect;
	UV_i16 uvs[4];
} Texture;

typedef struct Tim_Clut_8 {
	long id;
	long flags;
	long clut_bytes;
	Rect_i16 clut_rect;
	short clut[256];
	long texture_bytes;
	Rect_i16 texture_rect;
} Tim_Clut_8;

typedef struct Tim_Clut_4 {
	long id;
	long flags;
	long clut_bytes;
	Rect_i16 clut_rect;
	short clut[16];
	long texture_bytes;
	Rect_i16 texture_rect;
} Tim_Clut_4;

typedef struct Tim_Header {
	long id;
	long flags;
} Tim_Header;

typedef struct Texture_Array {
	Texture *items;
	long count;
	long start_index;
} Texture_Array;

Texture_Array load_all_textures_from_cmp_file(const char *file_name_cmp, const char *file_name_ttf);
Texture texture_upload_to_vram(void *opaque_tim4_or_tim8);

#endif // _TEXTURE_H
