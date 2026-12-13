#include "cut_quad.h"
#include "ending_effects.h"
#include "mission_event.h"
#include "stage_resources.h"
#include "view.h"

Task *createCutWind(const Vec4 *direction, short cut)
{
    CutWind *current = (CutWind *)createTask(updateCutWind, 23000, sizeof(CutWind), "PWind");
    int i;
    if (current) {
        current->alternate = drawCutWind;
        current->group = 17;
        copyVector(&current->direction, direction);
        current->cut = cut;
        for (i = 0; i < 16; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateCutWind(void *data)
{
    CutWind *current = (CutWind *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || current->cut != eventCut) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&delta, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&delta, &delta);
    scaleXYZ(&delta, &delta, 200);
    addVector(&current->center, &primaryCamera->eye, &delta);
    for (i = 0; i < 16; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->center);
            current->position[i].x += (randomUnit() + -0.5f) * 384;
            current->position[i].z += (randomUnit() + -0.5f) * 384;
            current->position[i].y += (randomUnit() + -0.5f) * 384;
            copyVector(&current->velocity[i], &current->direction);
            current->radius[i] = 150;
            ++current->phase[i];
            break;
        case 1:
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (distanceXYZ(&current->position[i], &current->center) > 240) {
                subtractVector(&delta, &current->position[i], &current->center);
                addVector(&current->position[i], &current->center, &delta);
                current->phase[i] = 0;
            }
        }
    }
    drawCutWind(data);
}

void drawCutWind(void *data)
{
    CutWind *wind = (CutWind *)data;
    renderCutWind(wind);
}

void renderCutWind(CutWind *wind)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].y = face[1].x = face[2].x = face[3].y = 0;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    if (currentStage == 4) {
        face[0].u = face[2].u = 0.5f / 256;
        face[1].u = face[3].u = 31.5f / 256;
        face[0].v = face[1].v = 0.5f / 256;
        face[2].v = face[3].v = 31.5f / 256;
    } else {
        face[0].u = face[2].u = 0.5f / 256;
        face[1].u = face[3].u = 63.5f / 256;
        face[0].v = face[1].v = 192.5f / 256;
        face[2].v = face[3].v = 255.5f / 256;
    }
    if (currentStage == 4)
        face[0].color = 0x40606060;
    else if (stageLayout == 1)
        face[0].color = 0x20606060;
    else
        face[0].color = 0x60606060;
    face[1].color = face[2].color = face[3].color = face[0].color;
    for (slot = 0; slot < 16; ++slot) {
        world.rows[3].x = FLOAT_COMPONENT(wind->position[slot].x);
        world.rows[3].y = -wind->position[slot].y;
        world.rows[3].z = FLOAT_COMPONENT(wind->position[slot].z);
        face[0].x = -wind->radius[slot];
        face[1].y = FLOAT_COMPONENT(wind->radius[slot]);
        face[2].y = -wind->radius[slot];
        face[3].x = FLOAT_COMPONENT(wind->radius[slot]);
        test = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, viewMatrix, test, face, BlendOne, 4);
    }
}

Task *createCutEnergy(short cut)
{
    CutEnergy *current = (CutEnergy *)createTask(updateCutEnergy, 23000, sizeof(CutEnergy), "TeEne");
    Vec4 from, to;
    if (current) {
        current->group = 3;
        from.x = 1500;
        from.y = -1548;
        from.z = 0;
        from.w = 1;
        to.x = 1498;
        to.y = -1138;
        to.z = -684;
        to.w = 1;
        current->light = createSpotlight(&from, &to, 100, 100, 0x40000080);
        current->cut = cut;
    }
    return current;
}

void updateCutEnergy(void *data)
{
    CutEnergy *effect = (CutEnergy *)data;
    if ((stageSignals & EndStage) || effect->cut != eventCut) {
        stopSpotlight(effect->light);
        destroyTask((Task *)data);
        return;
    }
    if ((eventCut == 4 && eventFrame > 150) || eventCut >= 5)
        effect->light->spin = 0.025f;
}

Task *createCutShot()
{
    CutShot *current = (CutShot *)createTask(updateCutShot, 23000, sizeof(CutShot), "TeSho");
    if (current) {
        current->group = 17;
        current->phase = 0;
        current->time = 100;
    }
    return current;
}

void updateCutShot(void *data)
{
    CutShot *current = (CutShot *)data;
    Vec4 target;
    if ((stageSignals & EndStage) || !current->time || !(missionFlags & SceneRunning)) {
        changeEnchant(current->glow, EnchantFading);
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        current->position.x = 1502;
        current->position.y = -1147;
        current->position.z = -1678;
        current->position.w = 1;
        target.x = 1480;
        target.y = -1000;
        target.z = -1800;
        target.w = 1;
        subtractVector(&current->velocity, &target, &current->position);
        normalizedVector(&current->velocity, &current->velocity);
        scaleXYZ(&current->velocity, &current->velocity, 10);
        current->glow = (Enchantment *)createEnchant(&current->position);
        current->delay = 80;
        ++current->phase;
        break;
    case 1:
        if (current->delay)
            --current->delay;
        else
            ++current->phase;
        break;
    case 2:
        addVector(&current->position, &current->position, &current->velocity);
    }
    if (current->time)
        --current->time;
}
