#include <stdlib.h>
#include <sys/types.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include <libcd.h>

#include "inline_n.h"
#include "globals.h"
#include "display.h"
#include "joypad.h"
#include "linear_algebra.h"
#include "camera.h"
#include "texture.h"
#include "object.h"
#include "track.h"
#include "utils.h"

extern char __heap_start, __sp;

Camera camera = {};
Object_List ships = {};
Object_List track02_scene = {};
Object *ship = NULL;
Track track = {};

void game_setup(void)
{
	InitHeap3((unsigned long*)&__heap_start, (unsigned long)(&__sp - &__heap_start - 0x5000));
	CdInit();

	display_init((CVECTOR){ .r = 0x18, .g = 0x18, .b = 0x18 });
	joypad_init();
	g_next_primitive_ptr = g_primitive_buffer[g_current_buffer_index];

	ships = object_list_load_from_files("\\ALLSH.CMP;1", "\\ALLSH.PRM;1");
	// rescue = object_list_load_from_files("\\RESCU.CMP;1", "\\RESCU.PRM;1");
	// track02_scene = object_list_load_from_files("\\TRACK02\\SCENE.CMP;1", "\\TRACK02\\SCENE.PRM;1");

	ship = ships.first;
	setVector(&ship->position, 32599, -347, -45310);

	track_load_vertices(&track, "\\TRACK02\\TRACK.TRV;1");
	track_load_faces(&track,    "\\TRACK02\\TRACK.TRF;1");
	track_load_sections(&track, "\\TRACK02\\TRACK.TRS;1");

	setVector(&camera.position, ship->position.vx, ship->position.vy - 200, ship->position.vz - 1000);
}

void game_update(void)
{
	ClearOTagR(g_ordering_table[g_current_buffer_index], ORDERING_TABLE_LENGTH);
	joypad_begin_frame();

	long camera_speed = 100;
	if (joypad_is_button_down(0, PAD_LEFT)) {
		camera.position.vx -= camera_speed / 10;
	}
	if (joypad_is_button_down(0, PAD_RIGHT)) {
		camera.position.vx += camera_speed / 10;
	}
	if (joypad_is_button_down(0, PAD_UP)) {
		camera.position.vz += camera_speed;
		ship->position.vz += camera_speed;
	}
	if (joypad_is_button_down(0, PAD_DOWN)) {
		camera.position.vz -= camera_speed;
		ship->position.vz -= camera_speed;
	}

	camera_look_at(&camera, camera.position, ship->position, &(VECTOR){0, -ONE, 0});
	track_render(&track, &camera);
	object_render(ship, &camera);
	// object_list_render(track02_scene, &camera);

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
