#ifndef CAMERA_H
#define CAMERA_H

#include <libgte.h>

typedef struct Camera {
  VECTOR position;
  SVECTOR rotation;
  MATRIX rotation_matrix;
  MATRIX lookat;
} Camera;

void camera_look_at(Camera *restrict camera, VECTOR eye, VECTOR target, VECTOR up);

#endif
