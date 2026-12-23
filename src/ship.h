#ifndef _SHIP_H
#define _SHIP_H

#include "object.h"
#include "track.h"
#include "linear_algebra.h"

typedef struct Ship {
	Object *object;
	VECTOR acceleration;
	VECTOR velocity;
	VECTOR drag;
	VECTOR right, up, forward;
	Rotation rotation;
	Rotation velocity_rotation;
	Rotation acceleration_rotation;
	short mass;
	short thrust_magnitude;
} Ship;

void ship_init(Ship *ship, Object *object, Track *track, VECTOR start_position);
void ship_update(Ship *ship);
void ship_render(const Ship *ship, Camera *camera);

#endif // #ifndef _SHIP_H
