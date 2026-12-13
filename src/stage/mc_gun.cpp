#include "mc_gun.h"
#include "send_effect.h"

void createMcGunEffect(Vec4 *position, Vec4 *direction, int option)
{
    McGun *current;
    int i;
    Vec4 delta;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 63;
        packEffectPosition(event.value, position);
        packEffectPosition(event.value + 3, direction);
        recordEffect(&event, 1);
    }
    current = (McGun *)createTask(updateMcGun, 23000, sizeof(McGun), "McGun");
    if (current) {
        current->alternate = drawMcGun;
        current->group = 17;
        copyVector(&current->origin, position);
        copyVector(&current->velocity, direction);
        addVector(&current->position, &current->origin, &current->velocity);
        current->timer = 30;
        for (i = 0; i < 10; ++i)
            current->trail.phase[i] = 0;
    }
    normalizedVector(&delta, direction);
    createMcSparks(position, &delta);
    createMcFlash(position, &delta);
    createMcSmoke(position, &delta);
    createMcGas(position, &delta);
}

void updateMcGun(void *data)
{
    McGun *current = (McGun *)data;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    addVector(&current->position, &current->position, &current->velocity);
    if (current->timer)
        --current->timer;
    updateMcGunTrail(current, &current->trail);
}

void drawMcGun(void *data)
{
    McGun *current = (McGun *)data;
    drawMcGunTrail(current, &current->trail);
}

void updateMcGunTrail(McGun *effect, McGunTrail *trail)
{
    int i;
    Vec4 delta;
    scaleXYZ(&delta, &effect->velocity, 0.2f);
    for (i = 0; i < 10; ++i) {
        switch (trail->phase[i]) {
        case 0:
            trail->delay[i] = (short)(i * 2);
            ++trail->phase[i];
            break;
        case 1:
            if (trail->delay[i]) {
                --trail->delay[i];
            } else {
                copyVector(&trail->position[i], &effect->position);
                copyVector(&trail->previous[i], &effect->position);
                trail->velocity[i].x = (randomUnit() + -0.5f) * 2;
                trail->velocity[i].y = (randomUnit() + -0.5f) * 2;
                trail->velocity[i].z = (randomUnit() + -0.5f) * 2;
                trail->velocity[i].w = 0;
                trail->alpha[i] = 100;
                ++trail->phase[i];
            }
            break;
        case 2:
            trail->velocity[i].y += 0.5f;
            copyVector(&trail->previous[i], &trail->position[i]);
            addVector(&trail->position[i], &trail->position[i], &trail->velocity[i]);
            addVector(&trail->position[i], &trail->position[i], &delta);
            if (trail->alpha[i] >= 10)
                trail->alpha[i] -= 10;
            else
                trail->alpha[i] = 0;
        }
    }
    drawMcGunTrail(effect, trail);
}
