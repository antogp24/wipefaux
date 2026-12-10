#include "texture.h"
#include "utils.h"
#include "lzss.h"
#include <libgpu.h>
#include <stdlib.h>

Texture_Array load_all_textures_from_cmp_file(const char *file_name)
{
	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(file_name, &file_byte_count);
	if (!file_bytes) {
		return (Texture_Array){};
	}
	u_long byte_index = 0;

	const u_long texture_count = (u_long)read_long_le(file_bytes, &byte_index);

	u_long *tims_offsets = malloc3(texture_count * sizeof(*tims_offsets));
	Texture *textures = malloc3(texture_count * sizeof(*textures));

	u_long tims_total_memory_size = 0;
	for (u_long i = 0; i < texture_count; i++) {
		const u_long current_tim_size = (u_long)read_long_le(file_bytes, &byte_index);
		tims_offsets[i] = tims_total_memory_size;
		tims_total_memory_size += current_tim_size;
	}

	u_char *tims_base_address = (u_char*)malloc3(tims_total_memory_size);

	lzss_decompress_data(&file_bytes[byte_index], tims_base_address);
	free3(file_bytes); // Now the file isn't needed anymore.

	for (u_long i = 0; i < texture_count; i++) {
		textures[i] = texture_upload_to_vram(tims_base_address + tims_offsets[i]);
	}

	free3(tims_offsets);
	free3(tims_base_address);

	Texture_Array result = {
		.count = texture_count,
		.items = textures, // This lives on for the whole game, so it doesn't need to be released.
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
