#include "cut_billboards.h"
#include "cut_debris.h"
#include "mission_event.h"
#include "wind.h"

Task *createRingDust(const Vec4 *position, float height, int mode)
{
    RingDust *current = (RingDust *)createTask(updateRingDust, 23000, sizeof(RingDust), "RDust");
    int i;
    if (current) {
        current->alternate = drawRingDust;
        current->group = 17;
        current->mode = (short)mode;
        copyVector(&current->center, position);
        current->height = height;
        current->cut = eventCut;
        for (i = 0; i < 40; ++i)
            current->sprites.phase[i] = 0;
    }
    return current;
}

#define LAUNCH_DUST(layer, vertical) \
    (layer).velocity[i].x = (randomUnit() + -0.5f) * 2; \
    (layer).velocity[i].y = (randomUnit() + vertical) * 2; \
    (layer).velocity[i].z = (randomUnit() + -0.5f) * 2; \
    (layer).velocity[i].w = 0

#define INIT_DUST(layer, spread, minimum) \
    (layer).tile[i] = (short)randomBelow(4); \
    (layer).radius[i] = randomUnit() * spread + minimum; \
    (layer).alpha[i] = 0; \
    (layer).life[i] = (short)randomBelow(60); \
    ++(layer).phase[i]

#define DRIFT_DUST(layer) \
    scaleXYZ(&(layer).velocity[i], &(layer).velocity[i], 0.98f); \
    addVector(&(layer).position[i], &(layer).position[i], &(layer).velocity[i]); \
    if (stageWind) { \
        scaleXYZ(&delta, &stageWind->velocity, 0.2f); \
        addVector(&(layer).position[i], &(layer).position[i], &delta); \
    } \
    (layer).radius[i] += 0.05f; \
    if ((layer).alpha[i] < (layer).life[i]) \
        (layer).alpha[i] += 1; \
    else \
        (layer).alpha[i] = (unsigned char)(layer).life[i]; \
    if ((layer).life[i]) \
        --(layer).life[i]; \
    else \
        (layer).phase[i] = 0

void updateRingDust(void *data)
{
    RingDust *current = (RingDust *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 40; ++i) {
        switch (current->sprites.phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 100;
            delta.y = (randomUnit() + -1) * current->height;
            delta.z = (randomUnit() + -0.5f) * 500;
            delta.w = 0;
            addVector(&current->sprites.position[i], &current->center, &delta);
            switch (current->mode) {
            case 0:
                LAUNCH_DUST(current->sprites, -0.5f);
                break;
            default:
                LAUNCH_DUST(current->sprites, -2);
            }
            INIT_DUST(current->sprites, 80, 30);
            break;
        case 1:
            if (!current->mode)
                current->sprites.velocity[i].y += 0.02f;
            DRIFT_DUST(current->sprites);
        }
    }
    drawRingDust(data);
}

void drawRingDust(void *data)
{
    RingDust *effect = (RingDust *)data;
    renderRingDust(effect);
}

void renderRingDust(RingDust *effect)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, effect->sprites, 40, LIVE_ONLY, 0, 0x383830, drawTextureQuad<InverseSourceAlpha>);
}

void stepRubbleDust(Rubble *effect, CutSprites<8> *sprites)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 8; ++i) {
        switch (sprites->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 60;
            delta.y = (randomUnit() + -0.5f) * 60;
            delta.z = (randomUnit() + -0.5f) * 60;
            delta.w = 0;
            addVector(&sprites->position[i], &effect->model.position, &delta);
            LAUNCH_DUST(*sprites, -2);
            INIT_DUST(*sprites, 30, 20);
            break;
        case 1:
            sprites->velocity[i].y += 0.02f;
            DRIFT_DUST(*sprites);
        }
    }
}

void drawRubbleDust(Rubble *effect, CutSprites<8> *sprites)
{
    renderRubbleDust(effect, sprites);
}

void renderRubbleDust(Rubble *effect, CutSprites<8> *sprites)
{
    ApiMatrix viewMatrix, world;
    DRAW_SPRITES(0, world, *sprites, 8, LIVE_ONLY, 0, 0x282820, drawTextureQuad<InverseSourceAlpha>);
}
