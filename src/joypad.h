#ifndef JOYPAD_H
#define JOYPAD_H

#include <sys/types.h>
#include <libetc.h>

typedef enum {
	PAD_SELECT   = PADselect,
	PAD_START    = PADstart,
	PAD_UP       = PADLup,
	PAD_RIGHT    = PADLright,
	PAD_DOWN     = PADLdown,
	PAD_LEFT     = PADLleft,
	PAD_TRIANGLE = PADRup,
	PAD_CIRCLE   = PADRright,
	PAD_CROSS    = PADRdown,
	PAD_SQUARE   = PADRleft,
	PAD_L2       = PADL2,
	PAD_R2       = PADR2,
	PAD_L1       = PADL1,
	PAD_R1       = PADL2,
} Pad_Button;

void joypad_init(void);
void joypad_begin_frame(void);
void joypad_end_frame(void);
u_long joypad_is_button_pressed(u_long index, Pad_Button button);
u_long joypad_is_button_down(u_long index, Pad_Button button);

#endif
