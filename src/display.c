#include "display.h"
#include "globals.h"
#include <libetc.h>

static Double_Buffer s_screen;

void display_init(CVECTOR clear_color)
{
	// Reset GPU
	ResetGraph(0);

	// Set the display area of the first buffer
	SetDefDispEnv(&s_screen.disp[0], 0, 0x0, SCREEN_RES_X, SCREEN_RES_Y);
	SetDefDrawEnv(&s_screen.draw[0], 0, 240, SCREEN_RES_X, SCREEN_RES_Y);

	// Set the display area of the second buffer
	SetDefDispEnv(&s_screen.disp[1], 0, 240, SCREEN_RES_X, SCREEN_RES_Y);
	SetDefDrawEnv(&s_screen.draw[1], 0, 0x0, SCREEN_RES_X, SCREEN_RES_Y);

	// Set the back/drawing buffer
	s_screen.draw[0].isbg = 1;
	s_screen.draw[1].isbg = 1;

	// Set the background clear color
	setRGB0(&s_screen.draw[0], clear_color.r, clear_color.g, clear_color.b);
	setRGB0(&s_screen.draw[1], clear_color.r, clear_color.g, clear_color.b);

	// Set the current initial buffer
	g_current_buffer_index = 0;
	PutDispEnv(&s_screen.disp[g_current_buffer_index]);
	PutDrawEnv(&s_screen.draw[g_current_buffer_index]);

	// Initialize and setup the GTE geometry offsets
	InitGeom();
	SetGeomOffset(SCREEN_CENTER_X, SCREEN_CENTER_Y);
	SetGeomScreen(SCREEN_Z);

	// Enable display
	SetDispMask(1);
}

// Draws the current frame primitives in the ordering table
void display_draw_frame(void)
{
	// Sync and wait for vertical blank
	DrawSync(0);
	VSync(0);

	// Set the current display & draw buffers
	PutDispEnv(&s_screen.disp[g_current_buffer_index]);
	PutDrawEnv(&s_screen.draw[g_current_buffer_index]);

	// Draw the ordering table for the current buffer
	DrawOTag(&g_ordering_table[g_current_buffer_index][ORDERING_TABLE_LENGTH - 1]);

	// Swap current buffer
	g_current_buffer_index = !g_current_buffer_index;

	// Reset next primitive pointer to the start of the primitive buffer
	g_next_primitive_ptr = g_primitive_buffer[g_current_buffer_index];
}
