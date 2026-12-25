#ifndef _SHIP_H
#define _SHIP_H

#include "object.h"
#include "track.h"
#include "linear_algebra.h"

typedef struct Ship {
	Object *object;
	Track_Section *nearest_track_section;
	VECTOR acceleration;
	VECTOR velocity;
	VECTOR drag;
	VECTOR right, up, forward;
	Rotation_i16 rotation;
	Rotation_i16 rotational_velocity;
	Rotation_i16 rotational_acceleration;
	short mass;
	long thrust_magnitude;
} Ship;

void ship_init(Ship *ship, Object *object, Track *track, VECTOR start_position);
void ship_update(Ship *ship);
void ship_render(const Ship *ship, Camera *camera);

#endif // #ifndef _SHIP_H
