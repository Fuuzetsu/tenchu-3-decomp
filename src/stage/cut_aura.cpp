#include "cut_sprites.h"
#include "mission_event.h"
#include "wind.h"

Task *createDarkAura(ModelLighting *model, short duration)
{
    DarkAura *current = (DarkAura *)createTask(updateDarkAura, 23000, sizeof(DarkAura), "DAura");
    int i;
    if (current) {
        current->alternate = drawDarkAura;
        current->group = 17;
        current->model = model;
        current->time = duration;
        for (i = 0; i < 32; ++i)
            current->sprites.phase[i] = 0;
    }
    return current;
}

void updateDarkAura(void *data)
{
    DarkAura *current = (DarkAura *)data;
    int i;
    if ((stageSignals & EndStage) || !current->time ||
        (current->model->renderFlags & 0x400) || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->center, current->model, 9);
    // Only the first half of these particles are drawn.
    for (i = 0; i < 32; ++i) {
        switch (current->sprites.phase[i]) {
        case 0:
            current->sprites.position[i].x = (randomUnit() + -0.5f) * 30;
            current->sprites.position[i].y = (randomUnit() + -0.5f) * 30;
            current->sprites.position[i].z = (randomUnit() + -0.5f) * 30;
            current->sprites.position[i].w = 0;
            addVector(&current->sprites.position[i], &current->sprites.position[i], &current->center);
            current->sprites.velocity[i].x = (randomUnit() + -0.5f) * 2;
            current->sprites.velocity[i].y = -randomUnit() - 0.5f;
            current->sprites.velocity[i].z = (randomUnit() + -0.5f) * 2;
            current->sprites.velocity[i].w = 0;
            current->sprites.tile[i] = (short)randomBelow(4);
            current->sprites.radius[i] = randomUnit() * 10 + 10;
            current->sprites.life[i] = (short)randomBelow(60);
            ++current->sprites.phase[i];
            break;
        case 1:
            current->sprites.velocity[i].y -= 0.01f;
            if (stageWind)
                addVector(&current->sprites.position[i], &current->sprites.position[i], &stageWind->velocity);
            addVector(&current->sprites.position[i], &current->sprites.position[i], &current->sprites.velocity[i]);
            current->sprites.radius[i] += 1;
            current->sprites.alpha[i] = (unsigned char)(current->sprites.life[i] * 2);
            if (current->sprites.life[i])
                --current->sprites.life[i];
            else if (current->time > 60)
                current->sprites.phase[i] = 0;
        }
    }
    if (current->time)
        --current->time;
    drawDarkAura(data);
}

Task *createHeadFlame(ModelLighting *model, short joint)
{
    HeadFlame *current = (HeadFlame *)createTask(updateHeadFlame, 23000, sizeof(HeadFlame), "HdMoe");
    int i;
    if (current) {
        current->alternate = drawHeadFlame;
        current->group = 17;
        current->model = model;
        current->joint = joint;
        for (i = 0; i < 30; ++i)
            current->phase[i] = 0;
        current->time = 60;
    }
    return current;
}

void updateHeadFlame(void *data)
{
    HeadFlame *current = (HeadFlame *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->time || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->center, current->model, current->joint);
    for (i = 0; i < 30; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.7f) * 20;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&current->position[i], &current->center, &delta);
            scaleXYZ(&current->velocity[i], &delta, 0.03f);
            current->tile[i] = (short)randomBelow(4);
            current->radius[i] = randomUnit() * 20 + 20;
            current->alpha[i] = 0;
            current->life[i] = (short)randomBelow(30);
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.1f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (!(current->life[i] % 6))
                current->tile[i] = (short)((current->tile[i] + 1) & 3);
            current->radius[i] -= 1;
            current->alpha[i] = (unsigned char)(current->life[i] * 3);
            if (current->life[i])
                --current->life[i];
            else if (current->time >= 30)
                current->phase[i] = 0;
        }
    }
    if (current->time)
        --current->time;
    drawHeadFlame(data);
}
