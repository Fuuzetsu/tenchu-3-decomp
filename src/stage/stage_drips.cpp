#include "cut_quad.h"
#include "effect_surface.h"
#include "stage.h"
#include "stage_drips.h"
#include "stage_ripple.h"

StageDrips *startStageDrips(const DripOrigin *origin)
{
    StageDrips *current = (StageDrips *)createTask(updateStageDrips, 23000, sizeof(StageDrips), "sizuk");
    int i;
    if (current) {
        current->alternate = drawStageDrips;
        current->group = 17;
        current->origin = origin;
        for (i = 0; i < 10; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateStageDrips(void *data)
{
    StageDrips *current = (StageDrips *)data;
    int i;
    Vec4 drift;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        switch (current->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 1000;
            drift.y = -800;
            drift.z = (randomUnit() + -0.5f) * 1000;
            drift.w = 0;
            addVector(&current->position[i], &current->origin->position, &drift);
            findEffectGround(&current->ground[i], current->position[i].x,
                             current->position[i].y, current->position[i].z);
            current->speed[i] = 0;
            current->delay[i] = (short)randomBelow(50);
            ++current->phase[i];
            break;
        case 1:
            if (!current->delay[i])
                ++current->phase[i];
            break;
        case 2:
            if (current->speed[i] < 12)
                current->speed[i] += 0.5f;
            current->position[i].y += current->speed[i];
            if (current->position[i].y >= current->ground[i]) {
                current->position[i].y = current->ground[i];
                if (current->position[i].z > -16000)
                    createStageRipple(&current->position[i]);
                current->phase[i] = 0;
                break;
            }
            // Retail compares Y against the preceding frame's X.
            if (current->position[i].y > current->origin->previousPosition.x + 200)
                current->phase[i] = 0;
        }
        if (current->delay[i])
            --current->delay[i];
    }
    drawStageDrips(data);
}

void drawStageDrips(void *data)
{
    StageDrips *current = (StageDrips *)data;
    int i;
    for (i = 0; i < 10; ++i) {
        if (!current->delay[i] && current->position[i].z > -16000)
            renderStageDrip(current, i);
    }
}

void renderStageDrip(StageDrips *effect, int i)
{
    ApiMatrix world, view;
    ApiVector4 point(effect->position[i].x, -effect->position[i].y, effect->position[i].z, 1);
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].x = effect->position[i].x - 4;
    v[0].y = -effect->position[i].y;
    v[0].z = FLOAT_COMPONENT(effect->position[i].z);
    v[1].x = effect->position[i].x + 4;
    v[1].y = -effect->position[i].y;
    v[1].z = FLOAT_COMPONENT(effect->position[i].z);
    v[2].x = effect->position[i].x - 4;
    v[2].y = -effect->position[i].y + 40;
    v[2].z = FLOAT_COMPONENT(effect->position[i].z);
    v[3].x = effect->position[i].x + 4;
    v[3].y = -effect->position[i].y + 40;
    v[3].z = FLOAT_COMPONENT(effect->position[i].z);
    v[0].u = v[2].u = 64.5f / 256;
    v[1].u = v[3].u = 95.5f / 256;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x20606060;
    EMIT_CUT_QUAD(world, view, point, v, InverseSourceAlpha, 4, return);
}
