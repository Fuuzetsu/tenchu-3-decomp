#include "effect_render.h"
#include "effect_vertices.h"
#include "portrait_flame.h"
#include "screen_capture.h"

void drawHazeParticle(PortraitFlame *flame, int index)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    effectProjection(0, &projection);
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    world.rows[3].x = FLOAT_COMPONENT(flame->position[index].x);
    world.rows[3].y = -flame->position[index].y;
    world.rows[3].z = FLOAT_COMPONENT(flame->position[index].z);
    v[0].x = -flame->size[index];
    v[1].x = FLOAT_COMPONENT(flame->size[index]);
    v[2].x = -flame->size[index];
    v[3].x = FLOAT_COMPONENT(flame->size[index]);
    v[0].y = -flame->size[index];
    v[1].y = -flame->size[index];
    v[2].y = FLOAT_COMPONENT(flame->size[index]);
    v[3].y = FLOAT_COMPONENT(flame->size[index]);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
#define FULL_CAPTURE
#include "../stage/capture_samples.inl"
    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawCaptureQuad));
    appendEffectFloat(0);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}
