#include "view.h"

void aimCamera(Camera *camera)
{
    Vec4 up, sight;
    float level, dot;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    up.w = 1.0f;
    subtractVector(&sight, &camera->target, &camera->eye);
    sight.w = 1.0f;

    // Avoid choosing a nearby point as the vertical reference.
    if (camera->eye.y > 29900.0f && camera->eye.y < 30100.0f)
        level = 32500.0f;
    else
        level = 30000.0f;
    normalizeXYZ(&sight);
    if (sight.x == 0.0f && sight.z == 0.0f) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = -1.0f;
        up.w = 1.0f;
    } else {
        dot = -sight.y * (level - camera->eye.y);
        up.x = dot * sight.x;
        up.y = dot * sight.y + level - camera->eye.y;
        up.z = dot * sight.z;
        normalizedVector(&up, &up);
    }
    if (up.x * up.x + up.y * up.y + up.z * up.z < 0.5f)
        up = camera->up;
    setCameraBasis(camera, &up);
}

void setCameraBasis(Camera *camera, const Vec4 *up)
{
    Matrix4 basis;
    identityMatrix(&basis);
    subtractVector(&basis.rows[2], &camera->target, &camera->eye);
    normalizedVector(&basis.rows[2], &basis.rows[2]);
    normalizedVector(&basis.rows[1], up);
    crossXYZ(&basis.rows[0], &basis.rows[1], &basis.rows[2]);
    normalizedVector(&basis.rows[0], &basis.rows[0]);
    copyVector(&camera->up, &basis.rows[1]);
    camera->up.w = 1.0f;
    copyVector(&camera->forward, &basis.rows[2]);
    camera->forward.w = 1.0f;
    matrixAngles(&camera->angles, &basis);
}
