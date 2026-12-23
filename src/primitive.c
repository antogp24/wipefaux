#include "primitive.h"
#include "common.h"
#include "texture.h"
#include "utils.h"
#include "inline_n.h"
#include "globals.h"
#include <libgte.h>
#include <malloc.h>

void primitive_load_from_prm_file_bytes(Primitive *restrict primitive, Texture_Array textures, u_char *restrict file_bytes, u_long *restrict byte_index)
{
	primitive->kind = read_short_be(file_bytes, byte_index);
	primitive->flags = read_short_be(file_bytes, byte_index);

	switch (primitive->kind) {

	case PRIMITIVE_KIND_FLAT_SHADED_TRIANGLE: {
		Flat_Shaded_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.flat_shaded_triangle = data;
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_TRIANGLE: {
		Flat_Shaded_Textured_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.flat_shaded_textured_triangle = data;
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_QUAD: {
		Flat_Shaded_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->color = read_color(file_bytes, byte_index);
		primitive->data.flat_shaded_quad = data;
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_QUAD: {
		Flat_Shaded_Textured_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.flat_shaded_textured_quad = data;
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TRIANGLE: {
		Goraud_Shaded_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		primitive->data.goraud_shaded_triangle = data;
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_TRIANGLE: {
		Goraud_Shaded_Textured_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.goraud_shaded_textured_triangle = data;
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_QUAD: {
		Goraud_Shaded_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		primitive->data.goraud_shaded_quad = data;
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_QUAD: {
		Goraud_Shaded_Textured_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.goraud_shaded_textured_quad = data;
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_LINE_ARRAY: {
		TODO("Loading code for FLAT_SHADED_LINE_ARRAY");
		Flat_Shaded_Line_Array *data = malloc3(sizeof(*data));
		primitive->data.flat_shaded_line_array = data;
	} break;

	case PRIMITIVE_KIND_T_SPRITE:
	case PRIMITIVE_KIND_B_SPRITE: {
		Sprite *data = malloc3(sizeof(*data));
		data->coord = read_short_be(file_bytes, byte_index);
		data->width = read_short_be(file_bytes, byte_index);
		data->height = read_short_be(file_bytes, byte_index);
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.sprite = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TRIANGLE: {
		Light_Sourced_Flat_Shaded_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->normal_index = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.light_sourced_flat_shaded_triangle = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_TRIANGLE: {
		Light_Sourced_Flat_Shaded_Textured_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->normal_index = read_short_be(file_bytes, byte_index);
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->color = read_color(file_bytes, byte_index);
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.light_sourced_flat_shaded_textured_triangle = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_QUAD: {
		Light_Sourced_Flat_Shaded_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->normal_index = read_short_be(file_bytes, byte_index);
		data->pad1 = read_short_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.light_sourced_flat_shaded_quad = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_QUAD: {
		Light_Sourced_Flat_Shaded_Textured_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->normal_index = read_short_be(file_bytes, byte_index);
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->color = read_color(file_bytes, byte_index);
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.light_sourced_flat_shaded_textured_quad = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TRIANGLE: {
		Light_Sourced_Goraud_Shaded_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->normals_indices); i++) {
			data->normals_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		primitive->data.light_sourced_goraud_shaded_triangle = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_TRIANGLE: {
		Light_Sourced_Goraud_Shaded_Textured_Triangle *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->normals_indices); i++) {
			data->normals_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.light_sourced_goraud_shaded_textured_triangle = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_QUAD: {
		Light_Sourced_Goraud_Shaded_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->normals_indices); i++) {
			data->normals_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		primitive->data.light_sourced_goraud_shaded_quad = data;
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_QUAD: {
		Light_Sourced_Goraud_Shaded_Textured_Quad *data = malloc3(sizeof(*data));
		for (u_long i = 0; i < ARRAY_COUNT(data->coords_indices); i++) {
			data->coords_indices[i] = read_short_be(file_bytes, byte_index);
		}
		for (u_long i = 0; i < ARRAY_COUNT(data->normals_indices); i++) {
			data->normals_indices[i] = read_short_be(file_bytes, byte_index);
		}
		data->texture_index = read_short_be(file_bytes, byte_index);
		data->clut = read_short_be(file_bytes, byte_index);
		data->tpage = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u = read_char(file_bytes, byte_index);
			data->uvs[i].v = read_char(file_bytes, byte_index);
		}
		data->pad1 = read_short_be(file_bytes, byte_index);
		for (u_long i = 0; i < ARRAY_COUNT(data->colors); i++) {
			data->colors[i] = read_color(file_bytes, byte_index);
		}
		const Texture *texture = slice_get_ptr(textures, data->texture_index);
		data->tpage = texture->tpage;
		data->clut = texture->clut;
		const UV_i16 uv_offset = texture->uvs[0];
		for (u_long i = 0; i < ARRAY_COUNT(data->uvs); i++) {
			data->uvs[i].u += uv_offset.u;
			data->uvs[i].v += uv_offset.v;
		}
		primitive->data.light_sourced_goraud_shaded_textured_quad = data;
	} break;

	case PRIMITIVE_KIND_SPLINE: {
		Spline *data = malloc3(sizeof(*data));
		data->control1 = read_svector_be(file_bytes, byte_index);
		data->position = read_svector_be(file_bytes, byte_index);
		data->control2 = read_svector_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.spline = data;
	} break;

	case PRIMITIVE_KIND_INFINITE_LIGHT: {
		Infinite_Light *data = malloc3(sizeof(*data));
		data->direction = read_svector_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		primitive->data.infinite_light = data;
	} break;

	case PRIMITIVE_KIND_POINT_LIGHT: {
		Point_Light *data = malloc3(sizeof(*data));
		data->position = read_lvector_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		data->start_falloff = read_short_be(file_bytes, byte_index);
		data->end_falloff = read_short_be(file_bytes, byte_index);
		primitive->data.point_light = data;
	} break;

	case PRIMITIVE_KIND_SPOT_LIGHT: {
		Spot_Light *data = malloc3(sizeof(*data));
		data->position = read_lvector_be(file_bytes, byte_index);
		data->direction = read_svector_be(file_bytes, byte_index);
		data->color = read_color(file_bytes, byte_index);
		data->start_falloff = read_short_be(file_bytes, byte_index);
		data->end_falloff = read_short_be(file_bytes, byte_index);
		data->cone_angle = read_short_be(file_bytes, byte_index);
		data->spread_angle = read_short_be(file_bytes, byte_index);
		primitive->data.spot_light = data;
	} break;

	case PRIMITIVE_KIND_NONE:
	case PRIMITIVE_KIND_FORCE_SHORT_SIZE:
		UNREACHABLE();
	}
	ASSERT(primitive->data.opaque != NULL);
}

void primitive_render(const Primitive *restrict primitive, const SVECTOR *restrict vertices)
{
	switch (primitive->kind) {

	case PRIMITIVE_KIND_FLAT_SHADED_TRIANGLE: {
		POLY_F3 *poly = (POLY_F3*)g_next_primitive_ptr;
		Flat_Shaded_Triangle *data = primitive->data.flat_shaded_triangle;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
		gte_avsz3();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyF3(poly);
			poly_set_rgb_0(poly, data->color);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_TRIANGLE: {
		POLY_FT3 *poly = (POLY_FT3*)g_next_primitive_ptr;
		Flat_Shaded_Textured_Triangle *data = primitive->data.flat_shaded_textured_triangle;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
		gte_avsz3();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyFT3(poly);
			poly_set_rgb_0(poly, data->color);
			poly->tpage = data->tpage;
			poly->clut = data->clut;
			poly_set_uv3_i8(poly, data->uvs);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TRIANGLE: {
		POLY_G3 *poly = (POLY_G3*)g_next_primitive_ptr;
		Goraud_Shaded_Triangle *data = primitive->data.goraud_shaded_triangle;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
		gte_avsz3();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyG3(poly);
			poly_set_rgb_012(poly, data->colors);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_TRIANGLE: {
		POLY_GT3 *poly = (POLY_GT3*)g_next_primitive_ptr;
		Goraud_Shaded_Textured_Triangle *data = primitive->data.goraud_shaded_textured_triangle;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
		gte_avsz3();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyGT3(poly);
			poly_set_rgb_012(poly, data->colors);
			poly->tpage = data->tpage;
			poly->clut = data->clut;
			poly_set_uv3_i8(poly, data->uvs);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_QUAD: {
		POLY_F4 *poly = (POLY_F4*)g_next_primitive_ptr;
		Flat_Shaded_Quad *data = primitive->data.flat_shaded_quad;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy0(&poly->x0);
		gte_ldv0(&vertices[data->coords_indices[3]]);
		gte_rtps();
		gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
		gte_avsz4();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyF4(poly);
			poly_set_rgb_0(poly, data->color);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_TEXTURED_QUAD: {
		POLY_FT4 *poly = (POLY_FT4*)g_next_primitive_ptr;
		Flat_Shaded_Textured_Quad *data = primitive->data.flat_shaded_textured_quad;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy0(&poly->x0);
		gte_ldv0(&vertices[data->coords_indices[3]]);
		gte_rtps();
		gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
		gte_avsz4();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyFT4(poly);
			poly_set_rgb_0(poly, data->color);
			poly->tpage = data->tpage;
			poly->clut = data->clut;
			poly_set_uv4_i8(poly, data->uvs);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_QUAD: {
		POLY_G4 *poly = (POLY_G4*)g_next_primitive_ptr;
		Goraud_Shaded_Quad *data = primitive->data.goraud_shaded_quad;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy0(&poly->x0);
		gte_ldv0(&vertices[data->coords_indices[3]]);
		gte_rtps();
		gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
		gte_avsz4();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyG4(poly);
			poly_set_rgb_0123(poly, data->colors);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_GORAUD_SHADED_TEXTURED_QUAD: {
		POLY_GT4 *poly = (POLY_GT4*)g_next_primitive_ptr;
		Goraud_Shaded_Textured_Quad *data = primitive->data.goraud_shaded_textured_quad;
		gte_ldv0(&vertices[data->coords_indices[0]]);
		gte_ldv1(&vertices[data->coords_indices[1]]);
		gte_ldv2(&vertices[data->coords_indices[2]]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy0(&poly->x0);
		gte_ldv0(&vertices[data->coords_indices[3]]);
		gte_rtps();
		gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
		gte_avsz4();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyGT4(poly);
			poly_set_rgb_0123(poly, data->colors);
			poly->tpage = data->tpage;
			poly->clut = data->clut;
			poly_set_uv4_i8(poly, data->uvs);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
		}
	} break;

	case PRIMITIVE_KIND_FLAT_SHADED_LINE_ARRAY: {
		Flat_Shaded_Line_Array *data = primitive->data.flat_shaded_line_array;
		for (short line_index = 0; line_index < data->line_count; line_index++) {
			Flat_Shaded_Line *line = &data->lines[line_index];
			LINE_F2 *poly = (LINE_F2*)g_next_primitive_ptr;
			setLineF2(poly);
			setXY2(poly, line->xy0.vx, line->xy0.vy, line->xy1.vx, line->xy1.vy);
			poly_set_rgb_0(poly, line->color);
			DrawPrim(poly);
		}
	} break;

	case PRIMITIVE_KIND_T_SPRITE: {
		TODO("Render code for T_SPRITE");
	} break;

	case PRIMITIVE_KIND_B_SPRITE: {
		TODO("Render code for B_SPRITE");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TRIANGLE: {
		TODO("Render code for LIGHT_SOURCED_FLAT_SHADED_TRIANGLE");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_TRIANGLE: {
		TODO("Render code for LIGHT_SOURCED_FLAT_SHADED_TEXTURED_TRIANGLE");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_QUAD: {
		TODO("Render code for LIGHT_SOURCED_FLAT_SHADED_QUAD");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_FLAT_SHADED_TEXTURED_QUAD: {
		TODO("Render code for LIGHT_SOURCED_FLAT_SHADED_TEXTURED_QUAD");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TRIANGLE: {
		TODO("Render code for LIGHT_SOURCED_GORAUD_SHADED_TRIANGLE");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_TRIANGLE: {
		TODO("Render code for LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_TRIANGLE");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_QUAD: {
		TODO("Render code for LIGHT_SOURCED_GORAUD_SHADED_QUAD");
	} break;

	case PRIMITIVE_KIND_LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_QUAD: {
		TODO("Render code for LIGHT_SOURCED_GORAUD_SHADED_TEXTURED_QUAD");
	} break;

	case PRIMITIVE_KIND_SPLINE: {
		TODO("Render code for SPLINE");
	} break;

	case PRIMITIVE_KIND_INFINITE_LIGHT: {
		TODO("Render code for INFINITE_LIGHT");
	} break;

	case PRIMITIVE_KIND_POINT_LIGHT: {
		TODO("Render code for POINT_LIGHT");
	} break;

	case PRIMITIVE_KIND_SPOT_LIGHT: {
		TODO("Render code for SPOT_LIGHT");
	} break;

	case PRIMITIVE_KIND_NONE:
	case PRIMITIVE_KIND_FORCE_SHORT_SIZE:
		UNREACHABLE();
	}
}
