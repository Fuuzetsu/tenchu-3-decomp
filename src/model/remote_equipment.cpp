#include "math_api.h"
#include "model.h"
#include "model_frame.h"
#include "model_motion.h"
#include "render.h"

// Apply the same Y conversion as drawLegacyMesh. The second binding
// can have an extra half turn before the converted joint transform.
#define BIND_REMOTE(matrix, joint)                                   \
    {                                                                \
        attachmentMatrix(&pose, model, joint, 0);                    \
        matrix.rows[0].x = FLOAT_COMPONENT(pose.rows[0].x);          \
        matrix.rows[0].y = -pose.rows[0].y;                          \
        matrix.rows[0].z = FLOAT_COMPONENT(pose.rows[0].z);          \
        matrix.rows[0].w = FLOAT_COMPONENT(pose.rows[0].w);          \
        matrix.rows[1].x = -pose.rows[1].x;                          \
        matrix.rows[1].y = FLOAT_COMPONENT(pose.rows[1].y);          \
        matrix.rows[1].z = -pose.rows[1].z;                          \
        matrix.rows[1].w = FLOAT_COMPONENT(pose.rows[1].w);          \
        matrix.rows[2].x = FLOAT_COMPONENT(pose.rows[2].x);          \
        matrix.rows[2].y = -pose.rows[2].y;                          \
        matrix.rows[2].z = FLOAT_COMPONENT(pose.rows[2].z);          \
        matrix.rows[2].w = FLOAT_COMPONENT(pose.rows[2].w);          \
        matrix.rows[3].x = FLOAT_COMPONENT(pose.rows[3].x);          \
        matrix.rows[3].y = -pose.rows[3].y;                          \
        matrix.rows[3].z = FLOAT_COMPONENT(pose.rows[3].z);          \
        matrix.rows[3].w = FLOAT_COMPONENT(pose.rows[3].w);          \
    }

#define DRAW_REMOTE(id)                 \
    SetTransform(WorldSlot, &world);    \
    drawLegacyItem(id)

#define DRAW_PAIR(first, second)               \
    BIND_REMOTE(world, 5)                      \
    DRAW_REMOTE(first);                        \
    apiRotateX(&world, 3.1415927f);            \
    apiRotateY(&other, 3.1415927f);            \
    apiMultiply(&world, &world, &other);       \
    BIND_REMOTE(other, 7)                      \
    apiMultiply(&world, &world, &other);       \
    DRAW_REMOTE(second)

void drawRemoteEffects()
{
    ApiMatrix world, other;
    int i;
    for (i = 0; i < remoteEffectCount; ++i) {
        ModelLighting *model = remoteEffectModels[i];
        int id = remoteEffectIds[i];
        if (model) {
            Matrix4 pose;
            switch (id) {
            case 95:
                BIND_REMOTE(world, 5)
                DRAW_REMOTE(89);
                break;
            case 89:
                BIND_REMOTE(world, 4)
                DRAW_REMOTE(id);
                break;
            case 90:
                BIND_REMOTE(world, 5)
                DRAW_REMOTE(id);
                BIND_REMOTE(other, 7)
                apiRotateY(&world, 3.1415927f);
                apiMultiply(&world, &world, &other);
                DRAW_REMOTE(id);
                break;
            case 73: case 77: case 91: case 99:
                DRAW_PAIR(id, id);
                break;
            case 85:
                DRAW_PAIR(85, 86);
                break;
            case 105:
                BIND_REMOTE(world, 5)
                DRAW_REMOTE(105);
                BIND_REMOTE(world, 7)
                DRAW_REMOTE(106);
                break;
            default:
                BIND_REMOTE(world, 5)
                DRAW_REMOTE(id);
            }
        }
    }
    remoteEffectCount = 0;
}
