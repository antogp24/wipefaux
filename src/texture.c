#include "texture.h"
#include "common.h"
#include "display.h"
#include "primitive.h"
#include "track.h"
#include "utils.h"
#include "lzss.h"

#include <libgpu.h>
#include <malloc.h>

static Texture g_textures[1<<7];
static long g_texture_count = 0;

Texture_Array load_all_textures_from_cmp_file(const char *file_name_cmp, const char *file_name_ttf)
{
	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(file_name_cmp, &file_byte_count);
	if (!file_bytes) {
		return (Texture_Array){};
	}
	u_long byte_index = 0;

	u_long texture_count = (u_long)read_long_le(file_bytes, &byte_index);

	u_long *tims_offsets = malloc3(texture_count * sizeof(*tims_offsets));

	u_long tims_total_memory_size = 0;
	for (u_long i = 0; i < texture_count; i++) {
		const u_long current_tim_size = (u_long)read_long_le(file_bytes, &byte_index);
		tims_offsets[i] = tims_total_memory_size;
		tims_total_memory_size += current_tim_size;
	}

	u_char *tims_base_address = (u_char*)malloc3(tims_total_memory_size);

	lzss_decompress_data(&file_bytes[byte_index], tims_base_address);
	free3(file_bytes); // Now the file isn't needed anymore.

	long start_index = g_texture_count;

	if (!file_name_ttf) {
		for (u_long i = 0; i < texture_count; i++) {
			g_textures[g_texture_count++] = texture_upload_to_vram(tims_base_address + tims_offsets[i]);
			ASSERT(g_texture_count <= ARRAY_COUNT(g_textures));
		}
		printf("[INFO]: Added %d textures, with start_index=%d for %s\n", texture_count, start_index, file_name_cmp);
	} else {
		u_long file_byte_count;
		u_char *file_bytes = (u_char*)read_entire_file(file_name_ttf, &file_byte_count);
		if (!file_bytes) {
			return (Texture_Array){};
		}
		u_long byte_index = 0;

		u_long num_tiles = file_byte_count / 42; // TODO: Replace this with sizeof(Track_Tile_in_TTF)
		Track_Tile *tiles = malloc3(num_tiles * sizeof(*tiles));

		ASSERT(num_tiles <= texture_count);
		texture_count = num_tiles;

		for (u_long tile_index = 0; tile_index < num_tiles; tile_index++) {
		    Track_Tile *tile = &tiles[tile_index];
			byte_index += 16 * sizeof(tile->index); // Skip the high resolution tile indices
			byte_index += 4  * sizeof(tile->index); // Skip the mid  resolution tile indices
			tile->index = read_short_be(file_bytes, &byte_index);

			g_textures[g_texture_count++] = texture_upload_to_vram(tims_base_address + tims_offsets[tile->index]);
			ASSERT(g_texture_count <= ARRAY_COUNT(g_textures));
		}

		free3(tiles);
		free3(file_bytes);
		printf("[INFO]: Added %d textures, with start_index=%d for %s, %s\n", texture_count, start_index, file_name_cmp, file_name_ttf);
	}

	free3(tims_offsets);
	free3(tims_base_address);

	Texture_Array result = {
		.items = &g_textures[start_index],
		.count = texture_count,
		.start_index = start_index,
	};
	return result;
}

Texture texture_upload_to_vram(void *opaque_tim4_or_tim8)
{
	Texture texture = {};
	Tim_Header *tim_header = opaque_tim4_or_tim8;

	switch (Tim_get_color_mode(*tim_header)) {

	case COLOR_MODE_CLUT_4_BIT: {
		Tim_Clut_4 *tim = (Tim_Clut_4*)tim_header;
		texture.kind = TEXTURE_KIND_CLUT_4_BIT;

		if (!tim->texture_rect.x && !tim->texture_rect.y) {
			// This happens when the texture is paired with a TTF (Track Tile Format) file.
			static u_short s_texture_x = SCREEN_W;
			static u_short s_texture_y = 0;
			const u_short max_texture_w = 8;
			const u_short max_texture_h = 32;

			ASSERT(tim->texture_rect.w <= max_texture_w);
			ASSERT(tim->texture_rect.h <= max_texture_h);
			tim->texture_rect.x = s_texture_x;
			tim->texture_rect.y = s_texture_y;

			s_texture_y += max_texture_h;
			if (s_texture_y >= VRAM_CENTER_Y) {
				s_texture_y = 0;
				s_texture_x += max_texture_w;
			}

			static u_short s_clut_x = SCREEN_W;
			static u_short s_clut_y = VRAM_CENTER_Y;
			const u_short max_clut_w = 16;
			const u_short max_clut_h = 1;

			ASSERT(tim->clut_rect.w <= max_clut_w);
			ASSERT(tim->clut_rect.h <= max_clut_h);
			tim->clut_rect.x = s_clut_x,
			tim->clut_rect.y = s_clut_y,
			tim->clut_rect.w = max_clut_w,
			tim->clut_rect.h = max_clut_h,

			s_clut_x += max_clut_w;
			if (s_clut_x >= SCREEN_W + 4 * max_clut_w) {
				s_clut_x = SCREEN_W;
				s_clut_y += max_clut_h;
			}
		}
		texture.texture_rect = tim->texture_rect;
		texture.clut_rect = tim->clut_rect;

		const u_short x = tim->texture_rect.x - TextureHOffset(tim->texture_rect.x);
		const u_short y = tim->texture_rect.y - TextureVOffset(tim->texture_rect.y);

		texture.uvs[0] = (UV_i16){ .u = (x << 2), .v = y };
		texture.uvs[1] = (UV_i16){ .u = ((x + tim->texture_rect.w) << 2) - 1, .v = y };
		texture.uvs[2] = (UV_i16){ .u = (x << 2), .v = y + tim->texture_rect.h - 1 };
		texture.uvs[3] = (UV_i16){ .u = ((x + tim->texture_rect.w) << 2) - 1, .v = y + tim->texture_rect.h - 1 };

		texture.tpage = make_tpage(COLOR_MODE_CLUT_4_BIT, TPAGE_TRANSLUCENT, texture.texture_rect.x, texture.texture_rect.y);
		texture.clut  = make_clut(texture.clut_rect.x >> 4, texture.clut_rect.y);

		// Load the CLUT rectangle to VRAM
		LoadImage((RECT*)&tim->clut_rect, (u_long*)(&tim->clut));
		DrawSync(0);

		// Load the Texture rectangle to VRAM
		LoadImage((RECT*)&tim->texture_rect, (u_long*)(tim + 1));
		DrawSync(0);
	} break;

	case COLOR_MODE_CLUT_8_BIT: {
		Tim_Clut_8 *tim = (Tim_Clut_8*)tim_header;
		texture.kind = TEXTURE_KIND_CLUT_8_BIT;
		texture.texture_rect = tim->texture_rect;
		texture.clut_rect = tim->clut_rect;

		const u_short x = tim->texture_rect.x - TextureHOffset(tim->texture_rect.x);
		const u_short y = tim->texture_rect.y - TextureVOffset(tim->texture_rect.y);

		texture.uvs[0] = (UV_i16){ .u = (x << 1), .v = y };
		texture.uvs[1] = (UV_i16){ .u = ((x + tim->texture_rect.w) << 1) - 1, .v = y };
		texture.uvs[2] = (UV_i16){ .u = (x << 1), .v = y + tim->texture_rect.h - 1 };
		texture.uvs[3] = (UV_i16){ .u = ((x + tim->texture_rect.w) << 1) - 1, .v = y + tim->texture_rect.h - 1 };

		texture.tpage = make_tpage(COLOR_MODE_CLUT_8_BIT, TPAGE_TRANSLUCENT, texture.texture_rect.x, texture.texture_rect.y);
		texture.clut  = make_clut(texture.clut_rect.x >> 4, texture.clut_rect.y);

		// Load the CLUT rectangle to VRAM
		LoadImage((RECT*)&tim->clut_rect, (u_long*)(&tim->clut));
		DrawSync(0);

		// Load the Texture rectangle to VRAM
		LoadImage((RECT*)&tim->texture_rect, (u_long*)(tim + 1));
		DrawSync(0);
	} break;
	}

	return texture;
}
