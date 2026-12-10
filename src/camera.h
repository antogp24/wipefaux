#ifndef CAMERA_H
#define CAMERA_H

#include "globals.h"

typedef struct {
  VECTOR position;
  SVECTOR rotation;
  MATRIX rotation_matrix;
  MATRIX lookat;
} Camera;

void camera_look_at(Camera *restrict camera, VECTOR eye, VECTOR target, const VECTOR *restrict up);

#endif
