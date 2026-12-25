#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include <libcd.h>
#include <malloc.h>

#include "inline_n.h"
#include "globals.h"
#include "display.h"
#include "joypad.h"
#include "linear_algebra.h"
#include "camera.h"
#include "object.h"
#include "track.h"
#include "ship.h"

extern char __heap_start, __sp;

Camera camera = {};
Object_List ship_objects = {};
Ship ship = {};
Track track = {};

void game_setup(void)
{
	InitHeap3((unsigned long*)&__heap_start, (unsigned long)(&__sp - &__heap_start - 0x5000));
	CdInit();

	display_init((CVECTOR){ .r = 0x18, .g = 0x18, .b = 0x18 });
	joypad_init();
	g_next_primitive_ptr = g_primitive_buffer[g_current_buffer_index];

	ship_objects = object_list_load_from_files("\\ALLSH.CMP;1", "\\ALLSH.PRM;1");

	track_load_from_dir(&track, "\\TRACK02");

	ship_init(&ship, object_list_find_by_index(&ship_objects, 2), &track, (VECTOR){32599, -347, -45310});
	camera.position = vector_sub(ship.object->position, ((VECTOR){0, 200, 1000}));
}

void game_update(void)
{
	ClearOTagR(g_ordering_table[g_current_buffer_index], ORDERING_TABLE_LENGTH);
	joypad_begin_frame();

	VECTOR up = {0, -ONE, 0};

	ship_update(&ship);
	camera.position = ship.object->position;
	vector_sub_eq(camera.position, vector_shr(ship.forward, 2));
	vector_add_eq(camera.position, vector_shr(up, 3));

	camera_look_at(&camera, camera.position, ship.object->position, up);
	track_render(&track, ship.nearest_track_section, &camera);
	ship_render(&ship, &camera);

	joypad_end_frame();
}

void game_render(void)
{
	display_draw_frame();
}

int main(void)
{
	game_setup();
	while (1) {
		game_update();
		game_render();
	}
	return 0;
}
