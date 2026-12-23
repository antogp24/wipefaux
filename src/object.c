#include "object.h"
#include "linear_algebra.h"
#include "utils.h"
#include <malloc.h>
#include <memory.h>
#include <stdio.h>

void object_render(const Object *object, Camera *camera)
{
	if (object) {
		MATRIX world_matrix;
		RotMatrix((SVECTOR*)&object->rotation, &world_matrix);
		TransMatrix(&world_matrix, (VECTOR*)&object->position);
		ScaleMatrix(&world_matrix, (VECTOR*)&object->scale);

		MATRIX view_matrix;
		CompMatrixLV(&camera->lookat, &world_matrix, &view_matrix);

		SetRotMatrix(&view_matrix);
		SetTransMatrix(&view_matrix);

		for (u_long i = 0; i < object->primitive_count; i++) {
			primitive_render(&object->primitives[i], object->vertices);
		}
	}
}

void object_list_extend(Object_List *destination, Object_List source)
{
	if (OBJECT_LIST_IS_EMPTY(*destination)) {
		*destination = source;
	} else {
		destination->last->next = source.first;
		source.first->prev = destination->last;
		destination->last = source.last;
	}
}

void object_list_make_circular(Object_List *list)
{
	list->first->prev = list->last;
	list->last->next = list->first;
}

Object *object_list_find_by_index(Object_List *list, u_long index)
{
	// TODO: If necessary, improve this to handle if the list is circular.
	u_long i = 0;
	for (Object *object = list->first; object != NULL; object = object->next) {
		if (i == index) {
			return object;
		}
		i++;
	}
	return NULL;
}

Object_List object_list_load_from_files(const char *restrict cmp_filename, const char *restrict prm_filename)
{
	Texture_Array textures = load_all_textures_from_cmp_file(cmp_filename, NULL);

	u_long file_byte_count;
	u_char *file_bytes = (u_char*)read_entire_file(prm_filename, &file_byte_count);
	if (!file_bytes) {
		return (Object_List){ .first = NULL, .last = NULL };
	}
	u_long byte_index = 0;

	Object_List result = {};
	result.first = malloc3(sizeof(*result.first));
	result.first->prev = NULL;

	static u_long s_object_count = 0;
	for (Object *object = result.first;;) {
		object->next = NULL;
		object->textures = textures;
		object->vertices = NULL;
		object->normals = NULL;
		object->primitives = NULL;

		for (u_long i = 0; i < ARRAY_COUNT(object->name); i++) {
			object->name[i] = read_char(file_bytes, &byte_index);
		}
		object->vertex_count = read_short_be(file_bytes, &byte_index);
		byte_index += 6; // skip unused bytes
		object->normal_count = read_short_be(file_bytes, &byte_index);
		byte_index += 6; // skip unused bytes
		object->primitive_count = read_short_be(file_bytes, &byte_index);
		byte_index += 22; // skip unused bytes
		object->flags = read_short_be(file_bytes, &byte_index);
		byte_index += 26; // skip unused bytes
		object->origin.vx = read_long_be(file_bytes, &byte_index);
		object->origin.vy = read_long_be(file_bytes, &byte_index);
		object->origin.vz = read_long_be(file_bytes, &byte_index);
		byte_index += 48; // skip unused bytes

		if (object->vertex_count > 0) {
			object->vertices = malloc3(object->vertex_count * sizeof(*object->vertices));
			for (u_long i = 0; i < object->vertex_count; i++) {
				object->vertices[i].vx = read_short_be(file_bytes, &byte_index);
				object->vertices[i].vy = read_short_be(file_bytes, &byte_index);
				object->vertices[i].vz = read_short_be(file_bytes, &byte_index);
				byte_index += sizeof(short); // skip padding
			}
		}

		if (object->normal_count > 0) {
			object->normals = malloc3(object->normal_count * sizeof(*object->normals));
			for (u_long i = 0; i < object->normal_count; i++) {
				object->normals[i].vx = read_short_be(file_bytes, &byte_index);
				object->normals[i].vy = read_short_be(file_bytes, &byte_index);
				object->normals[i].vz = read_short_be(file_bytes, &byte_index);
				byte_index += sizeof(short); // skip padding
			}
		}

		if (object->primitive_count > 0) {
			object->primitives = malloc3(object->primitive_count * sizeof(*object->primitives));
			for (u_long i = 0; i < object->primitive_count; i++) {
				primitive_load_from_prm_file_bytes(&object->primitives[i], object->textures, file_bytes, &byte_index);
			}
		}

		object->position = object->origin;
		object->rotation = (SVECTOR){ 0, 0, 0 };
		object->scale = (VECTOR){ ONE, ONE, ONE };

		s_object_count++;
		printf("[INFO]: Loaded object #%d: \"%s\"\n", s_object_count, object->name);

		if (byte_index < file_byte_count) {
			Object *it = object;
			it->next = malloc3(sizeof(*it));
			object = object->next;
			object->prev = it;
		} else {
			result.last = object;
			break;
		}
	}
	free3(file_bytes);

	return result;
}

void object_list_render(Object_List list, Camera *restrict camera)
{
	const long threshold = 700000000;

	for (Object *object = list.first; object != list.last; object = object->next) {
		VECTOR diff = vector_subtract(object->position, camera->position);
		long distance_squared = vector_length_squared(diff);
		if (distance_squared <= threshold) {
			object_render(object, camera);
		}
	}
}
