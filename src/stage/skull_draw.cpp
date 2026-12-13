#include "controller.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "enemy_aura.h"
#include "screen.h"
#include "screen_capture.h"

void renderSkullAura(SkullAura *aura, int viewIndex)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    int count = 4, joint, i;
    if (aura->model->viewDetail[viewIndex] == 2)
        count = 2;
    if (aura->model->viewDetail[viewIndex] == 3)
        count = 1;
    effectProjection(viewIndex, &projection);
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
    for (joint = 0; joint < 11; ++joint) {
        for (i = 0; i < count; ++i) {
            world.rows[3].x = FLOAT_COMPONENT(aura->position[joint][i].x);
            world.rows[3].y = -aura->position[joint][i].y;
            world.rows[3].z = FLOAT_COMPONENT(aura->position[joint][i].z);
            v[0].x = -aura->size[joint][i];
            v[1].x = 0.0f;
            v[2].x = 0.0f;
            v[3].x = FLOAT_COMPONENT(aura->size[joint][i]);
            v[0].y = 0.0f;
            v[1].y = -aura->size[joint][i];
            v[2].y = FLOAT_COMPONENT(aura->size[joint][i]);
            v[3].y = 0.0f;
#include "capture_quad.inl"
        }
    }
}
