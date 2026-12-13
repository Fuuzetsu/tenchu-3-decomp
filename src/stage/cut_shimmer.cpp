#include "cut_debris.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "mission_event.h"
#include "screen_capture.h"
#include "view.h"
#include "wind.h"

Task *createShimmer(const Vec4 *direction)
{
    Shimmer *current = (Shimmer *)createTask(updateShimmer, 23000, sizeof(Shimmer), "shimm");
    int i;
    if (current) {
        current->alternate = drawShimmer;
        current->group = 17;
        copyVector(&current->direction, direction);
        current->cut = eventCut;
        for (i = 0; i < 20; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateShimmer(void *data)
{
    Shimmer *current = (Shimmer *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&delta, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&delta, &delta);
    scaleXYZ(&delta, &delta, 30);
    addVector(&current->center, &primaryCamera->eye, &delta);
    for (i = 0; i < 20; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 100;
            delta.y = (randomUnit() + -0.5f) * 100;
            delta.z = (randomUnit() + -0.5f) * 100;
            delta.w = 0;
            addVector(&current->position[i], &current->center, &delta);
            scaleXYZ(&current->velocity[i], &current->direction, randomUnit() * 0.2f + 0.9f);
            current->radius[i] = randomUnit() * 16 + 16;
            current->life[i] = (short)randomBelow(30);
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.1f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 0.1f);
                addVector(&current->position[i], &current->position[i], &delta);
            }
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
        }
    }
    drawShimmer(data);
}

void drawShimmer(void *data)
{
    Shimmer *effect = (Shimmer *)data;
    renderShimmer(effect);
}

void renderShimmer(Shimmer *effect)
{
    ApiMatrix world, view, projection;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    enum { viewIndex = 0 };
    effectProjection(0, &projection);
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x80ffffff;
    for (i = 0; i < 20; ++i) {
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = -effect->radius[i];
        v[1].x = FLOAT_COMPONENT(effect->radius[i]);
        v[2].x = -effect->radius[i];
        v[3].x = FLOAT_COMPONENT(effect->radius[i]);
        v[0].y = -effect->radius[i];
        v[1].y = -effect->radius[i];
        v[2].y = FLOAT_COMPONENT(effect->radius[i]);
        v[3].y = FLOAT_COMPONENT(effect->radius[i]);
#define FULL_CAPTURE
#define UNCLAMPED_CAPTURE
#include "capture_quad.inl"
#undef UNCLAMPED_CAPTURE
#undef FULL_CAPTURE
    }
}
