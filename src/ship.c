#include "ship.h"
#include "common.h"
#include "linear_algebra.h"
#include "joypad.h"
#include "primitive.h"
#include "globals.h"
#include "track.h"

#include <memory.h>

void ship_init(Ship *ship, Object *object, Track *track, VECTOR start_position)
{
	ship->object = object;
	ship->object->position = start_position;
	ship->mass = 150;

	long min_distance = LONG_MAX;
	Track_Section *section = track->sections;
	do {
		VECTOR d = vector_clamp_16_bit(vector_sub(start_position, section->center));
		long distance = vector_length_fp12(d);
		if (distance < min_distance) {
			min_distance = distance;
			ship->nearest_track_section = section;
		}
		section = section->next;
	} while (section != track->sections);

	//printf("[INFO]: Track section with id=%d is the closest to the ship, and has distance=%d\n", ship->nearest_track_section->id, min_distance);
}

static void ship_update_nearest_track_section(Ship *ship)
{
	ASSERT(ship->nearest_track_section);

	long min_distance = LONG_MAX;
	Track_Section *section = ship->nearest_track_section;
	for (u_long i = 0; i < 5; i++) {
		VECTOR d = vector_clamp_16_bit(vector_sub(ship->object->position, section->center));
		long distance = vector_length_fp12(d);
		if (distance < min_distance) {
			min_distance = distance;
			ship->nearest_track_section = section;
		}
		section = section->next;
	}

	//printf("[INFO]: Track section with id=%d is the closest to the ship, and has distance=%d\n", ship->nearest_track_section->id, min_distance);
}

void ship_update(Ship *ship)
{
	const short thrust_max = 15000;

	if (joypad_is_button_down(0, PAD_CROSS)) {
		clamped_increment(ship->thrust_magnitude, 3000, thrust_max);
	} else if (ship->thrust_magnitude > 0) {
		ship->thrust_magnitude -= thrust_max;
	}

	if (joypad_is_button_down(0, PAD_LEFT)) {
		if (ship->rotational_velocity.yaw > 0) {
			ship->rotational_velocity.yaw >>= 1;
		}
		ship->rotational_velocity.yaw -= 128;
	} else if (joypad_is_button_down(0, PAD_RIGHT)) {
		if (ship->rotational_velocity.yaw < 0) {
			ship->rotational_velocity.yaw >>= 1;
		}
		ship->rotational_velocity.yaw += 128;
	} else {
		if (ship->rotational_velocity.yaw > 0) {
			clamped_decrement(ship->rotational_velocity.yaw, 128, 0);
		} else if (ship->rotational_velocity.yaw < 0) {
			clamped_increment(ship->rotational_velocity.yaw, 128, 0);
		}
	}
	if (ship->rotational_velocity.yaw < -2048) ship->rotational_velocity.yaw = -2048;
	if (ship->rotational_velocity.yaw > +2048) ship->rotational_velocity.yaw = +2048;

	if (joypad_is_button_down(0, PAD_UP)) {
		ship->rotation.pitch -= 10;
	}
	if (joypad_is_button_down(0, PAD_DOWN)) {
		ship->rotation.pitch += 10;
	}

	// Apply a roll based on the ship's yaw angular velocity.
	ship->rotational_velocity.roll = ship->rotational_velocity.yaw >> 4;
	ship->rotational_velocity.roll -= ship->rotational_velocity.roll >> 1;

	get_rotation_basis(&ship->right, &ship->up, &ship->forward, ship->rotation);

	long speed = vector_length(ship->velocity);
	VECTOR new_velocity = vector_scale_fp12(ship->forward, speed);
	ship->acceleration = vector_sub(new_velocity, ship->velocity);

	VECTOR section_normal = vector_from_svector(ship->nearest_track_section->normal);
	VECTOR base_to_ship = vector_sub(ship->object->position, ship->nearest_track_section->base_vertex);
	long height = MAX(vector_dot_fp12(section_normal, base_to_ship), 50);

	VECTOR attraction_force_down = vector_scale(vector_negate(section_normal), 100);
	VECTOR attraction_force_up = vector_div_scalar(vector_scale(section_normal, 30000), height);

	VECTOR thrust = vector_scale_fp12(ship->forward, ship->thrust_magnitude);
	VECTOR forces = {};
	vector_add_eq(forces, thrust);
	vector_add_eq(forces, attraction_force_down);
	vector_add_eq(forces, attraction_force_up);

	VECTOR new_acceleration = vector_div_scalar(forces, ship->mass);

	vector_add_eq(ship->acceleration, new_acceleration);
	vector_add_eq(ship->velocity, ship->acceleration);
	vector_add_eq(ship->object->position, vector_shr(ship->velocity, 6));

	ship_update_nearest_track_section(ship);

	// Applying the rotational velocity.
	ship->rotation.yaw += ship->rotational_velocity.yaw >> 6;
	ship->rotation.pitch += ship->rotational_velocity.pitch;
	ship->rotation.roll += ship->rotational_velocity.roll >> 1;

	// Decaying the roll to 0, slowly.
	ship->rotation.roll -= ship->rotation.roll >> 3;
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

#if !defined(NDEBUG) && CONFIG_SHOW_SHIP_XYZ_AXIS
	/* Drawing the XYZ axis */ {
		SVECTOR rotation = {};
		MATRIX world_matrix;
		RotMatrix(&rotation, &world_matrix);
		TransMatrix(&world_matrix, &ship->object->position);
		ScaleMatrix(&world_matrix, &ship->object->scale);

		MATRIX view_matrix;
		CompMatrixLV(&camera->lookat, &world_matrix, &view_matrix);

		SetRotMatrix(&view_matrix);
		SetTransMatrix(&view_matrix);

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
	}
#endif
}
