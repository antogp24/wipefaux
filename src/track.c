#include "track.h"
#include "inline_n.h"
#include "globals.h"
#include "primitive.h"
#include "utils.h"
#include "linear_algebra.h"

#include <libgte.h>
#include <malloc.h>
#include <string.h>

void track_load_from_dir(Track *track, const char *path)
{
	track->textures.start_index = -1;

	char buffer0[32];
	strncpy(buffer0, path, sizeof buffer0);
	char buffer1[32];
	strncpy(buffer1, path, sizeof buffer1);

	u_long path_length = strlen(path);
	bool ok;

	strncpy(buffer0 + path_length, "\\LIBRARY.CMP;1", sizeof(buffer0) - path_length);
	strncpy(buffer1 + path_length, "\\LIBRARY.TTF;1", sizeof(buffer1) - path_length);
	ok = track_load_textures(track, buffer0, buffer1);
	ASSERT(ok);

	strncpy(buffer0 + path_length, "\\TRACK.TRV;1", sizeof(buffer0) - path_length);
	ok = track_load_vertices(track, buffer0);
	ASSERT(ok);

	strncpy(buffer0 + path_length, "\\TRACK.TRF;1", sizeof(buffer0) - path_length);
	ok = track_load_faces(track, buffer0);
	ASSERT(ok);

	strncpy(buffer0 + path_length, "\\TRACK.TRS;1", sizeof(buffer0) - path_length);
	ok = track_load_sections(track, buffer0);
	ASSERT(ok);
}

bool track_load_textures(Track *track, const char *cmp_filename, const char *ttf_filename)
{
	track->textures = load_all_textures_from_cmp_file(cmp_filename, ttf_filename);
	return track->textures.items != NULL;
}

bool track_load_vertices(Track *track, const char *trv_filename)
{
	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(trv_filename, &file_byte_count);
	if (!file_bytes) {
		return false;
	}
	u_long byte_index = 0;

	track->num_vertices = file_byte_count / sizeof(VECTOR);
	track->vertices = (VECTOR*)malloc3(track->num_vertices * sizeof(VECTOR));
	if (!track->vertices) {
		return false;
	}

	for (u_long vertex_index = 0; vertex_index < track->num_vertices; vertex_index++) {
		track->vertices[vertex_index] = read_lvector_be(file_bytes, &byte_index);
	}

	free3(file_bytes);
	return true;
}

bool track_load_faces(Track *track, const char *trf_filename)
{
	ASSERT(track->textures.start_index >= 0);

	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(trf_filename, &file_byte_count);
	if (!file_bytes) {
		return false;
	}
	u_long byte_index = 0;

	track->num_faces = file_byte_count / sizeof(Track_Face_in_TRF);
	track->faces = (Track_Face*)malloc3(track->num_faces * sizeof(Track_Face));
	if (!track->faces) {
		return false;
	}

	for (u_long face_index = 0; face_index < track->num_faces; face_index++) {
		Track_Face *face = &track->faces[face_index];
		for (u_long i = 0; i < ARRAY_COUNT(face->indices); i++) {
			face->indices[i] = read_short_be(file_bytes, &byte_index);
		}
		face->normal = read_svector_be_skip_pad(file_bytes, &byte_index);
		face->texture = read_char(file_bytes, &byte_index);
		face->flags = read_char(file_bytes, &byte_index);
		face->color = read_color(file_bytes, &byte_index);

		ASSERT(face->texture + track->textures.start_index <= CHAR_MAX);
		Texture *texture = slice_get_ptr(track->textures, face->texture);
		face->texture += track->textures.start_index;
		face->tpage = texture->tpage;
		face->clut = texture->clut;
		for (u_long i = 0; i < ARRAY_COUNT(face->uvs); i++) {
			face->uvs[i] = texture->uvs[i];
		}
		if (face->flags & TRACK_FACE_FLAG_FLIP_TEXTURE) {
			SWAP(face->uvs[0], face->uvs[1]);
			SWAP(face->uvs[2], face->uvs[3]);
		}
	}

	free3(file_bytes);
	return true;
}

bool track_load_sections(Track *track, const char *trs_filename)
{
	ASSERT(track->faces);

	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(trs_filename, &file_byte_count);
	if (!file_bytes) {
		return false;
	}
	u_long byte_index = 0;

	track->num_sections = file_byte_count / TRACK_SECTION_SIZE_IN_BYTES;
	track->sections = (Track_Section*)malloc3(track->num_sections * sizeof(Track_Section));
	if (!track->sections) {
		return false;
	}

	for (u_long section_index = 0; section_index < track->num_sections; section_index++) {
		Track_Section *section = &track->sections[section_index];
		byte_index += 4; // Skipping information about junction index.
		section->prev = track->sections + read_long_be(file_bytes, &byte_index);
		section->next = track->sections + read_long_be(file_bytes, &byte_index);
		section->center = read_lvector_be_skip_pad(file_bytes, &byte_index);
		byte_index += 118; // Skipping idk.
		section->face_start = read_short_be(file_bytes, &byte_index);
		section->face_count = read_short_be(file_bytes, &byte_index);
		byte_index += 4; // Skipping idk.
		section->flags = read_short_be(file_bytes, &byte_index);
		section->id = read_short_be(file_bytes, &byte_index);
		section->id = section_index;
		byte_index += 2; // Skipping idk.

		// Setting the normal of the entire section to be the normal of any of its base faces.
		// Also setting the base vertex, useful for finding the projected distance from the ship to the base of the section.
		for (u_long face_index = 0; face_index < track->num_faces; face_index++) {
			Track_Face *face = &track->faces[section->face_start + face_index];
			if (face->flags & TRACK_FACE_FLAG_BASE) {
				section->normal = face->normal;
				section->base_vertex = track->vertices[face->indices[0]];
				break;
			}
		}
	}

	free3(file_bytes);
	return true;
}

static void track_draw_face_recursive(
	const Track_Face *face,
	SVECTOR v[4],
	UV_i16 uv[4],
	long level,
	long subdivision_depth)
{
	if (level >= subdivision_depth) {
		POLY_FT4 *poly = (POLY_FT4*)g_next_primitive_ptr;
		gte_ldv0(&v[0]);
		gte_ldv1(&v[1]);
		gte_ldv2(&v[2]);
		gte_rtpt();
		gte_nclip();
		short nclip;
		gte_stopz(&nclip);
		if (nclip < 0) {
			return;
		}
		gte_stsxy0(&poly->x0);
		gte_ldv0(&v[3]);
		gte_rtps();
		gte_stsxy3(&poly->x1, &poly->x2, &poly->x3);
		gte_avsz4();
		long otz;
		gte_stotz(&otz);
		if (otz > 0 && otz < ORDERING_TABLE_LENGTH) {
			SetPolyFT4(poly);
			poly_set_rgb_0(poly, face->color);
			poly->tpage = face->tpage;
			poly->clut = face->clut;
			poly_set_uv4_i8(poly, uv);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly);
			g_next_primitive_ptr += sizeof(*poly);
#if !defined(NDEBUG) && CONFIG_SHOW_TRACK_SUBDIVISION_FACES_WIREFRAME
			LINE_F2 *line;
			CVECTOR wireframe_color = { .r = 255, .g = 255, .b = 0 };
			// v0---v1
			// |     |
			// |     |
			// v2---v3

			line = (LINE_F2*)g_next_primitive_ptr;
			setLineF2(line);
			setXY2(line, poly->x0, poly->y0, poly->x1, poly->y1);
			poly_set_rgb_0(line, wireframe_color);
			DrawPrim(line);

			line = (LINE_F2*)g_next_primitive_ptr;
			setLineF2(line);
			setXY2(line, poly->x1, poly->y1, poly->x3, poly->y3);
			poly_set_rgb_0(line, wireframe_color);
			DrawPrim(line);

			line = (LINE_F2*)g_next_primitive_ptr;
			setLineF2(line);
			setXY2(line, poly->x3, poly->y3, poly->x2, poly->y2);
			poly_set_rgb_0(line, wireframe_color);
			DrawPrim(line);

			line = (LINE_F2*)g_next_primitive_ptr;
			setLineF2(line);
			setXY2(line, poly->x2, poly->y2, poly->x0, poly->y0);
			poly_set_rgb_0(line, wireframe_color);
			DrawPrim(line);
#endif
		}
	} else {
		SVECTOR vm01 = vector_get_midpoint(v[0], v[1]); //  v0---vm01---v1
		SVECTOR vm02 = vector_get_midpoint(v[0], v[2]); //  |            |
		SVECTOR vm03 = vector_get_midpoint(v[0], v[3]); // vm02  vm03   vm13
		SVECTOR vm13 = vector_get_midpoint(v[1], v[3]); //  |            |
		SVECTOR vm23 = vector_get_midpoint(v[2], v[3]); //  v2---vm23---v3

		SVECTOR subquad0[4] = { v[0], vm01, vm02, vm03 }; // top-left subquad.
		SVECTOR subquad1[4] = { vm01, v[1], vm03, vm13 }; // top-right subquad.
		SVECTOR subquad2[4] = { vm02, vm03, v[2], vm23 }; // bottom-left subquad.
		SVECTOR subquad3[4] = { vm03, vm13, vm23, v[3] }; // bottom-right subquad.

		UV_i16 uvm01 = uv_i16_get_midpoint(uv[0], uv[1]); //  uv0---uvm01---uv1
		UV_i16 uvm02 = uv_i16_get_midpoint(uv[0], uv[2]); //   |             |
		UV_i16 uvm03 = uv_i16_get_midpoint(uv[0], uv[3]); // uvm02  uvm03  uvm13
		UV_i16 uvm13 = uv_i16_get_midpoint(uv[1], uv[3]); //   |             |
		UV_i16 uvm23 = uv_i16_get_midpoint(uv[2], uv[3]); //  uv2---uvm23---uv3

		UV_i16 subuv0[4] = { uv[0], uvm01, uvm02, uvm03 }; // top-left subquad of UVs.
		UV_i16 subuv1[4] = { uvm01, uv[1], uvm03, uvm13 }; // top-right subquad of UVs.
		UV_i16 subuv2[4] = { uvm02, uvm03, uv[2], uvm23 }; // bottom-left subquad of UVs.
		UV_i16 subuv3[4] = { uvm03, uvm13, uvm23, uv[3] }; // bottom-right subquad of UVs.

		track_draw_face_recursive(face, subquad0, subuv0, level+1, subdivision_depth);
		track_draw_face_recursive(face, subquad1, subuv1, level+1, subdivision_depth);
		track_draw_face_recursive(face, subquad2, subuv2, level+1, subdivision_depth);
		track_draw_face_recursive(face, subquad3, subuv3, level+1, subdivision_depth);
	}
}

static void track_render_section(const Track *track, const Track_Section *section, Camera *camera, long subdivision_depth)
{
	VECTOR position = {};
	VECTOR scale = { .vx = ONE, .vy = ONE, .vz = ONE };
	SVECTOR rotation = {};

	MATRIX world_matrix;
	RotMatrix(&rotation, &world_matrix);
	TransMatrix(&world_matrix, &position);
	ScaleMatrix(&world_matrix, &scale);

	MATRIX view_matrix;
	CompMatrixLV(&camera->rotation_matrix, &world_matrix, &view_matrix);

	SetRotMatrix(&view_matrix);
	SetTransMatrix(&view_matrix);

	for (u_long face_index = 0; face_index < section->face_count; face_index++) {
		Track_Face *face = &track->faces[section->face_start + face_index];
		SVECTOR v[4] = {
			[0] = svector_from_vector(vector_clamp_16_bit(vector_sub(track->vertices[face->indices[1]], camera->position))),
			[1] = svector_from_vector(vector_clamp_16_bit(vector_sub(track->vertices[face->indices[0]], camera->position))),
			[2] = svector_from_vector(vector_clamp_16_bit(vector_sub(track->vertices[face->indices[2]], camera->position))),
			[3] = svector_from_vector(vector_clamp_16_bit(vector_sub(track->vertices[face->indices[3]], camera->position))),
		};
		track_draw_face_recursive(face, v, face->uvs, 0, subdivision_depth);
	}

#if !defined(NDEBUG) && CONFIG_SHOW_TRACK_SECTIONS_NORMAL_VECTOR
	/* Drawing the section normal vector */ {
		SVECTOR center = svector_from_vector(vector_clamp_16_bit(vector_sub(section->center, camera->position)));

		POLY_F3 *poly_normal_start;
		{
			SVECTOR v0 = center;
			poly_normal_start = (POLY_F3*)g_next_primitive_ptr;
			SetPolyF3(poly_normal_start);
			setRGB0(poly_normal_start, 0, 0, 0);
			long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_normal_start->x0, (long*)&poly_normal_start->x1, (long*)&poly_normal_start->x2, NULL, NULL);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_normal_start);
			g_next_primitive_ptr += sizeof(*poly_normal_start);
		}

		POLY_F3 *poly_normal_end;
		{
			poly_normal_end = (POLY_F3*)g_next_primitive_ptr;
			SetPolyF3(poly_normal_end);
			setRGB0(poly_normal_end, 0, 0, 0);
			SVECTOR v0 = vector_add(center, vector_shr(section->normal, 3));
			long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_normal_end->x0, (long*)&poly_normal_end->x1, (long*)&poly_normal_end->x2, NULL, NULL);
			addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_normal_end);
			g_next_primitive_ptr += sizeof(*poly_normal_end);
		}

		LINE_F2 *line = (LINE_F2*)g_next_primitive_ptr;
		setLineF2(line);
		setXY2(line, poly_normal_start->x0, poly_normal_start->y0, poly_normal_end->x0, poly_normal_end->y0);
		setRGB0(line, 0, 255, 255);
		DrawPrim(line);
	}
#endif
}

void track_render(const Track *track, Track_Section *section_closest_to_ship, Camera *camera)
{
	Track_Section *section;

	// Drawing sections ahead of the ship.
	section = section_closest_to_ship;
	for (long i = 0; i < 20; i++) {
		long subdivision_depth = 0;
		if (i < 4) subdivision_depth = 1;
		if (i < 2) subdivision_depth = 2;
		track_render_section(track, section, camera, subdivision_depth);
		section = section->next;
	}

	// Drawing sections behind the ship.
	// It starts with the section behind the ship, because that one was already rendered in the previous loop.
	section = section_closest_to_ship->prev;
	for (long i = 0; i < 2; i++) {
		long subdivision_depth = 0;
		if (i < 4) subdivision_depth = 1;
		if (i < 2) subdivision_depth = 2;
		track_render_section(track, section, camera, subdivision_depth);
		section = section->prev;
	}
}
