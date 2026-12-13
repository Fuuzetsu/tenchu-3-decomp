#include "gero.h"
#include "effect_surface.h"

void checkGeroGround(GeroSpray *spray, int drop)
{
    CollisionBody body;
    CollisionResult hit;
    int result;
    Vec4 normal;
    float height;

    if (spray->timer[drop] > 0 && !spray->landed) {
        copyVector(&body.position, &spray->position[drop]);
        body.radius = 40;
        result = traceBody(&body, &spray->velocity[drop], &hit, 0x40000, 0x200050);
        if (result) {
            // Wall contacts sample the clearance but leave no mark.
            normal.x = FLOAT_COMPONENT(hit.face.normal.x);
            normal.y = FLOAT_COMPONENT(hit.face.normal.y);
            normal.z = FLOAT_COMPONENT(hit.face.normal.z);
            normal.w = 1;
            height = effectClearance(&spray->position[0], body.radius);
        } else {
            result = traceEffectGround(&height, spray->position[drop].x, spray->position[drop].y + 50,
                                        spray->position[drop].z, &normal);
            if (spray->position[drop].y > height)
                result = 0;
            if (result && !spray->landed) {
                spray->position[drop].x = FLOAT_COMPONENT(spray->position[drop].x);
                spray->position[drop].y = height - 3;
                spray->position[drop].z = FLOAT_COMPONENT(spray->position[drop].z);
                spray->position[drop].w = FLOAT_COMPONENT(spray->position[drop].w);
                createGeroMarks(&spray->position[drop], &normal, height);
                spray->landed = 1;
            }
        }
    }
}
