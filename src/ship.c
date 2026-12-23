#include "ship.h"
#include "common.h"
#include "linear_algebra.h"
#include "joypad.h"
#include "primitive.h"
#include "globals.h"

#include <memory.h>

#define SHIP_THRUST_MAX 700

void ship_init(Ship *ship, Object *object, Track *track, VECTOR start_position)
{
	ship->object = object;
	ship->object->position = start_position;
	ship->mass = 150;
}

void ship_update(Ship *ship)
{
	if (joypad_is_button_down(0, PAD_CROSS)) {
		ship->thrust_magnitude = MIN(ship->thrust_magnitude + 10, SHIP_THRUST_MAX);
	} else if (ship->thrust_magnitude > 0) {
		ship->thrust_magnitude = MAX(ship->thrust_magnitude - 100, 0);
	}

	if (joypad_is_button_down(0, PAD_LEFT)) {
		ship->rotation.yaw -= 10;
	}
	if (joypad_is_button_down(0, PAD_RIGHT)) {
		ship->rotation.yaw += 10;
	}
	if (joypad_is_button_down(0, PAD_DOWN)) {
		ship->rotation.pitch -= 10;
	}
	if (joypad_is_button_down(0, PAD_UP)) {
		ship->rotation.pitch += 10;
	}
	get_rotation_basis(&ship->right, &ship->up, &ship->forward, ship->rotation);

	short speed = vector_length(ship->velocity);
	VECTOR new_velocity = vector_scale_fp12(ship->forward, speed);
	ship->acceleration = vector_subtract(new_velocity, ship->velocity);

	VECTOR thrust = vector_scale_fp12(ship->forward, ship->thrust_magnitude);
	VECTOR forces = {};
	forces = vector_add(forces, thrust);

	VECTOR new_acceleration = vector_div_scalar(forces, ship->mass);

	ship->acceleration = vector_add(ship->acceleration, new_acceleration);
	ship->velocity = vector_add(ship->velocity, ship->acceleration);
	ship->object->position = vector_add(ship->object->position, ship->velocity);
}

void ship_render(const Ship *ship, Camera *camera)
{
	ASSERT(ship->object);

	MATRIX rotation_matrix = get_rotation_matrix_from_basis(ship->right, ship->up, ship->forward);

	MATRIX world_matrix;
	memcpy(&world_matrix, &rotation_matrix, sizeof(MATRIX));
	TransMatrix(&world_matrix, &ship->object->position);
	ScaleMatrix(&world_matrix, &ship->object->scale);

	MATRIX view_matrix;
	CompMatrixLV(&camera->lookat, &world_matrix, &view_matrix);

	SetRotMatrix(&view_matrix);
	SetTransMatrix(&view_matrix);

	for (u_long i = 0; i < ship->object->primitive_count; i++) {
		primitive_render(&ship->object->primitives[i], ship->object->vertices);
	}

#if !defined(NDEBUG) && 1
	POLY_F3 *poly_center;
	{
		SVECTOR v0 = {};
		poly_center = (POLY_F3*)g_next_primitive_ptr;
		SetPolyF3(poly_center);
		setRGB0(poly_center, 0, 0, 0);
		long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_center->x0, (long*)&poly_center->x1, (long*)&poly_center->x2, NULL, NULL);
		addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_center);
		g_next_primitive_ptr += sizeof(*poly_center);
	}

	POLY_F3 *poly_axis_right;
	{
		poly_axis_right = (POLY_F3*)g_next_primitive_ptr;
		SetPolyF3(poly_axis_right);
		setRGB0(poly_axis_right, 0, 0, 0);
		SVECTOR v0 = svector_from_vector(vector_shr(ship->right, 4));
		long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_axis_right->x0, (long*)&poly_axis_right->x1, (long*)&poly_axis_right->x2, NULL, NULL);
		addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_axis_right);
		g_next_primitive_ptr += sizeof(*poly_axis_right);
	}

	POLY_F3 *poly_axis_up;
	{
		poly_axis_up = (POLY_F3*)g_next_primitive_ptr;
		SetPolyF3(poly_axis_up);
		setRGB0(poly_axis_up, 0, 0, 0);
		SVECTOR v0 = svector_from_vector(vector_shr(vector_negate(ship->up), 4));
		long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_axis_up->x0, (long*)&poly_axis_up->x1, (long*)&poly_axis_up->x2, NULL, NULL);
		addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_axis_up);
		g_next_primitive_ptr += sizeof(*poly_axis_up);
	}

	POLY_F3 *poly_axis_forward;
	{
		poly_axis_forward = (POLY_F3*)g_next_primitive_ptr;
		SetPolyF3(poly_axis_forward);
		setRGB0(poly_axis_forward, 0, 0, 0);
		SVECTOR v0 = svector_from_vector(vector_shr(ship->forward, 3));
		long otz = RotTransPers3(&v0, &v0, &v0, (long*)&poly_axis_forward->x0, (long*)&poly_axis_forward->x1, (long*)&poly_axis_forward->x2, NULL, NULL);
		addPrim(&g_ordering_table[g_current_buffer_index][otz], poly_axis_forward);
		g_next_primitive_ptr += sizeof(*poly_axis_forward);
	}

	LINE_F2 *line;

	line = (LINE_F2*)g_next_primitive_ptr;
	setLineF2(line);
	setXY2(line, poly_center->x0, poly_center->y0, poly_axis_right->x0, poly_axis_right->y0);
	setRGB0(line, 255, 0, 0);
	DrawPrim(line);

	line = (LINE_F2*)g_next_primitive_ptr;
	setLineF2(line);
	setXY2(line, poly_center->x0, poly_center->y0, poly_axis_up->x0, poly_axis_up->y0);
	setRGB0(line, 0, 255, 0);
	DrawPrim(line);

	line = (LINE_F2*)g_next_primitive_ptr;
	setLineF2(line);
	setXY2(line, poly_center->x0, poly_center->y0, poly_axis_forward->x0, poly_axis_forward->y0);
	setRGB0(line, 0, 0, 255);
	DrawPrim(line);
#endif
}
