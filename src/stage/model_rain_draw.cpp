#include "effect_render.h"
#include "effect_vertices.h"
#include "model_draw.h"
#include "model_rain.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_rain.h"

#define RAIN_UV(frame, n) \
    quad[(n) + 1].u = rainTiles[frame].corners[n].u / 4096.0f; \
    quad[(n) + 1].v = rainTiles[frame].corners[n].v / 4096.0f

#define RAIN_TILE(frame) \
    RAIN_UV(frame, 0); \
    RAIN_UV(frame, 1); \
    RAIN_UV(frame, 2); \
    RAIN_UV(frame, 3)

void renderModelRain(ModelRain *rain, int advance)
{
    float alpha = 0;
    int amount = rain->count;
    ApiMatrix world, view;
    ApiVector4 center;
    ModelDrop *drop;
    TexturedPoint quad[5];
    int slot;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    if (rain->source->viewDetail[0] > 1)
        return;
    if (stageViewMode == 1)
        return;
    if (rain->source->renderFlags & 0x200)
        return;
    if ((rain->source->submittedFrame == renderFrame) == 0)
        return;
    if (rain->source->position.x > 8400 && rain->source->position.x < 9600 &&
        rain->source->position.z < -2600 && !currentStage)
        return;

    drop = rain->drops;
    alpha = 0.66f;
    quad[1].color = quad[2].color = quad[3].color = quad[4].color = 0x202020;
    quad[0].color = (((unsigned)(64.0f * alpha) & 255) << 24) | 0x808080;
    limitRainCount(&amount, &rain->source->position);
    quad[0].x = quad[0].y = quad[0].z = quad[1].z = quad[2].z = quad[3].z = quad[4].z = 0;
    for (slot = 0; slot < amount; ++slot) {
        if (advance) {
            int bone = randomBelow(15);
            Vec4 a, b;
            jointPosition(&a, rain->source, rainBones[bone].from);
            jointPosition(&b, rain->source, rainBones[bone].to);
            interpolateVector(&drop->position, &a, &b, randomUnit());
            drop->position.y -= randomUnit() * 20.0f;
            drop->size = randomUnit() * 25.0f + 15.0f;
        }
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(drop->position.x);
        world.rows[3].y = -drop->position.y;
        world.rows[3].z = FLOAT_COMPONENT(drop->position.z);
        if (currentStage == 4) {
            RAIN_TILE(4);
        } else {
            if (advance) {
                int frame = randomBelow(4);
                RAIN_TILE(frame);
            } else {
                RAIN_TILE(0);
            }
        }
        quad[0].u = (quad[1].u + quad[2].u + quad[3].u + quad[4].u) / 4.0f;
        quad[0].v = (quad[1].v + quad[2].v + quad[3].v + quad[4].v) / 4.0f;
        quad[2].x = quad[4].x = drop->size * 0.33f;
        quad[1].x = quad[3].x = -drop->size * 0.33f;
        quad[3].y = quad[4].y = drop->size * 0.33f;
        quad[1].y = quad[2].y = -drop->size * 0.33f;

        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        // A rejected drop consumes a loop iteration without advancing the pointer.
        if (rejectEffect(0, center))
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>)));
        appendEffectFloat(center.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_WORLD_VERTEX(quad[0]);
        APPEND_WORLD_VERTEX(quad[1]);
        APPEND_WORLD_VERTEX(quad[2]);
        APPEND_WORLD_VERTEX(quad[4]);
        APPEND_WORLD_VERTEX(quad[3]);
        APPEND_WORLD_VERTEX(quad[1]);
        appendEffectWord(6);
        endEffect();
        ++drop;
    }
}

#undef RAIN_TILE
#undef RAIN_UV
