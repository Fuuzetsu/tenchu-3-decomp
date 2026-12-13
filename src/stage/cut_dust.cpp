#include "cut_actions.h"
#include "cut_sprites.h"
#include "effect_surface.h"
#include "mission_event.h"
#include "view.h"
#include "wind.h"

Task *createCutDust()
{
    CutDust *current = (CutDust *)createTask(updateCutDust, 23000, sizeof(CutDust), "CDust");
    int i;
    if (current) {
        current->alternate = drawCutDust;
        current->group = 17;
        for (i = 0; i < 60; ++i)
            current->sprites.phase[i] = 0;
        current->time = 1000;
    }
    return current;
}

void updateCutDust(void *data)
{
    short alpha;
    CutDust *fog = (CutDust *)data;
    int slot;
    Vec4 delta;
    if ((stageSignals & EndStage) || !fog->time || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    subtractVector(&delta, &primaryCamera->target, &primaryCamera->eye);
    normalizedVector(&delta, &delta);
    scaleXYZ(&delta, &delta, 200);
    addVector(&fog->center, &primaryCamera->eye, &delta);
    for (slot = 0; slot < 60; ++slot) {
        switch (fog->sprites.phase[slot]) {
        case 0: {
            delta.x = (randomUnit() + -0.5f) * 1200;
            delta.y = (randomUnit() + -1) * 40;
            delta.z = (randomUnit() + -0.5f) * 1200;
            delta.w = 0;
            addVector(&fog->sprites.position[slot], &fog->center, &delta);
            fog->sprites.position[slot].y =
                effectClearance(&fog->sprites.position[slot], 1) - randomUnit() * 50;
            fog->sprites.velocity[slot].x = (randomUnit() + -0.5f) * 0.7f;
            fog->sprites.velocity[slot].y = -0.02f;
            fog->sprites.velocity[slot].z = (randomUnit() + -0.5f) * 0.7f;
            fog->sprites.velocity[slot].w = 0;
            fog->sprites.tile[slot] = (short)randomBelow(4);
            fog->sprites.radius[slot] = randomUnit() * 90 + 60;
            fog->sprites.alpha[slot] = 0;
            fog->sprites.life[slot] = (short)(randomBelow(300) + 300);
            if (fog->sprites.life[slot] > fog->time)
                fog->sprites.life[slot] = fog->time;
            ++fog->sprites.phase[slot];
            break;
        }
        case 1:
            addVector(&fog->sprites.position[slot], &fog->sprites.position[slot], &fog->sprites.velocity[slot]);
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 0.2f);
                addVector(&fog->sprites.position[slot], &fog->sprites.position[slot], &delta);
            }
            fog->sprites.radius[slot] += (randomUnit() + -0.5f) * 0.2f;
            alpha = (short)truncateFloat((2400 - distanceXYZ(&fog->center, &fog->sprites.position[slot])) / 2400 * 80);
            if (fog->sprites.alpha[slot] < alpha)
                ++fog->sprites.alpha[slot];
            else
                fog->sprites.alpha[slot] = (unsigned char)alpha;
            if (fog->sprites.life[slot] / 4 < alpha)
                fog->sprites.alpha[slot] = (unsigned char)(fog->sprites.life[slot] / 4);
            if (fog->sprites.life[slot])
                --fog->sprites.life[slot];
            else if (fog->time >= 300)
                fog->sprites.phase[slot] = 0;
            if (distanceXZ(&fog->center, &fog->sprites.position[slot]) > 1200)
                fog->sprites.phase[slot] = 0;
        }
    }
    if (fog->time)
        --fog->time;
    drawCutDust(data);
}
