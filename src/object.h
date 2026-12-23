#ifndef OBJECT_H
#define OBJECT_H

#include "camera.h"
#include "primitive.h"
#include "texture.h"

// Object declaration
typedef struct Object Object;
struct Object {
	char name[16]; // Model name (16 characters/bytes)
	short flags;   // Flags dictating how the object should be displayed

	short vertex_count; // Number of vertices
	SVECTOR *vertices;  // Pointer to 3D vertices (buffer)

	short normal_count; // Number of normals
	SVECTOR *normals;   // Pointer to 3D normals

	short primitive_count; // Number of Primitives
	Primitive *primitives; // Pointer to Z Sort Primitives

	Texture_Array textures; // Array of textures used by this object

	VECTOR  origin;   // Origin position (x, y, z)
	SVECTOR rotation; // Model rotation
	VECTOR  position; // Model position
	VECTOR  scale;    // Model scale
	Object *next;     // Pointer to the next object in the linked list
	Object *prev;     // Pointer to the previous object in the linked list
};

void object_render(const Object *restrict object, Camera *restrict camera);

typedef struct Object_List {
	Object *first;
	Object *last;
} Object_List;

#define OBJECT_LIST_IS_EMPTY(object_list) ((object_list).first == NULL && (object_list).last == NULL)

void object_list_extend(Object_List *destination, Object_List source);
void object_list_make_circular(Object_List *list);
Object *object_list_find_by_index(Object_List *list, u_long index);
Object_List object_list_load_from_files(const char *restrict cmp_filename, const char *restrict prm_filename);
void object_list_render(Object_List list, Camera *restrict camera);

#endif // ifndef OBJECT_H
