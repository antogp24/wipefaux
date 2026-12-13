#ifndef DISPLAY_H
#define DISPLAY_H

#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

#define VIDEO_MODE 0
#define VRAM_H 512
#define VRAM_CENTER_Y (VRAM_H >> 1)
#define SCREEN_W 320
#define SCREEN_H 240
#define SCREEN_CENTER_X (SCREEN_W >> 1)
#define SCREEN_CENTER_Y (SCREEN_H >> 1)
#define SCREEN_Z 160

typedef struct Double_Buffer {
  DRAWENV draw[2];
  DISPENV disp[2];
} Double_Buffer;

void display_init(CVECTOR clear_color);
void display_draw_frame(void);

#endif
