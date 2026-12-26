#ifndef _TRACK_H
#define _TRACK_H

#include "common.h"
#include "primitive.h"
#include "texture.h"
#include "camera.h"

typedef enum {
	TRACK_FACE_FLAG_BASE = BIT(0),
	TRACK_FACE_FLAG_WEAPON_GRID_LEFT = BIT(1),
	TRACK_FACE_FLAG_FLIP_TEXTURE = BIT(2),
	TRACK_FACE_FLAG_WEAPON_GRID_RIGHT = BIT(3),
	TRACK_FACE_FLAG_START_GRID = BIT(4),
	TRACK_FACE_FLAG_SPEED_UP = BIT(5),

	TRACK_FACE_FLAG_FORCE_CHAR_SIZE = BIT(8 - 1),
} __attribute__((__packed__)) Track_Face_Flags;

STATIC_ASSERT(sizeof(Track_Face_Flags) == sizeof(char), track_face_flags_has_expected_size);

typedef struct Track_Face_in_TRF {
	short indices[4];
	short normal_x, normal_y, normal_z;
	char texture;
	Track_Face_Flags flags;
	CVECTOR color;
} Track_Face_in_TRF;

typedef struct Track_Face {
	short indices[4];
	Track_Face_Flags flags;
	SVECTOR normal;
	CVECTOR color;
	char texture;
	short clut;
	short tpage;
	UV_i16 uvs[4];
} Track_Face;

typedef struct Track_Section Track_Section;
struct Track_Section {
	short id;
	short flags;
	Track_Section *prev;
	Track_Section *next;
	VECTOR center;
	VECTOR base_vertex;
	SVECTOR normal;
	short face_count;
	short face_start;
};

#define TRACK_SECTION_SIZE_IN_BYTES 156

typedef struct Track {
	Texture_Array textures;
	long num_vertices;
	VECTOR *vertices;
	long num_faces;
	Track_Face *faces;
	long num_sections;
	Track_Section *sections;
} Track;

typedef struct Track_Tile {
	u_short index;
} Track_Tile;

void track_load_from_dir(Track *track, const char *path);
bool track_load_textures(Track *track, const char *cmp_filename, const char *ttf_filename);
bool track_load_vertices(Track *track, const char *trv_filename);
bool track_load_faces(Track *track, const char *trf_filename);
bool track_load_sections(Track *track, const char *trs_filename);
void track_render(const Track *restrict track, Track_Section *restrict section_closest_to_ship, Camera *restrict camera);

#endif // _TRACK_H
