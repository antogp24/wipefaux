#include "joypad.h"

static u_long s_pad_states[2];
static u_long s_pad_last_frame_states[2];

void joypad_init(void)
{
	// NOTE: It assumes the second controller will never be used.
	PadInit(0);
}

void joypad_begin_frame(void)
{
	// NOTE: It assumes the second controller will never be used.
	s_pad_states[0] = PadRead(0);
}

void joypad_end_frame(void)
{
	s_pad_last_frame_states[0] = s_pad_states[0];
	s_pad_last_frame_states[1] = s_pad_states[1];
}

u_long joypad_is_button_pressed(u_long index, Pad_Button button)
{
	u_long flag = _PAD(index, button);
	return (s_pad_states[index] & flag) & ~(s_pad_last_frame_states[index] & flag);
}

u_long joypad_is_button_down(u_long index, Pad_Button button)
{
	return s_pad_states[index] & _PAD(index, button);
}
