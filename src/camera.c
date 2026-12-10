#include "camera.h"
#include "linear_algebra.h"
#include <memory.h>

void camera_look_at(Camera *restrict camera, VECTOR eye, VECTOR target, const VECTOR *restrict up)
{
	const VECTOR zforward = vector_subtract(target, eye);
	const VECTOR z = vector_normalized(&zforward);

	const VECTOR xright = vector_cross(&z, up);
	const VECTOR x = vector_normalized(&xright);

	const VECTOR yup = vector_cross(&z, &x);
	const VECTOR y = vector_normalized(&yup);

	camera->lookat.m[0][0] = x.vx; camera->lookat.m[0][1] = x.vy; camera->lookat.m[0][2] = x.vz;
	camera->lookat.m[1][0] = y.vx; camera->lookat.m[1][1] = y.vy; camera->lookat.m[1][2] = y.vz;
	camera->lookat.m[2][0] = z.vx; camera->lookat.m[2][1] = z.vy; camera->lookat.m[2][2] = z.vz;

	memcpy(camera->rotation_matrix.m, camera->lookat.m, sizeof(camera->lookat.m));
	memset(camera->rotation_matrix.t, 0, sizeof(camera->rotation_matrix.t));

	VECTOR pos = vector_negate(eye);

	VECTOR t;
	ApplyMatrixLV(&camera->lookat, &pos, &t);
	TransMatrix(&camera->lookat, &t);
}
