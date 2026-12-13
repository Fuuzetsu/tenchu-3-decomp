#include "enchantment.h"
#include "send_effect.h"

#define INIT_BURST() \
    current->time = 60; \
    current->flash.phase = 0; \
    for (i = 0; i < 30; ++i) \
        current->dust.phase[i] = 0

Task *endEnchantment(ModelLighting *model, short joint)
{
    EnchantBurst *current = (EnchantBurst *)createTask(updateEnchantBurst, 23000, sizeof(EnchantBurst), "Enced");
    int i;
    if (current) {
        current->alternate = drawEnchantBurst;
        current->group = 17;
        jointPosition(&current->center, model, joint);
        INIT_BURST();
    }
    return current;
}

Task *endEnchant(Vec4 *position)
{
    EnchantBurst *current;
    int i;
    RECORD_POINT_EFFECT(100, position);
    current = (EnchantBurst *)createTask(updateEnchantBurst, 23000, sizeof(EnchantBurst), "Enced");
    if (current) {
        current->alternate = drawEnchantBurst;
        current->group = 17;
        copyVector(&current->center, position);
        INIT_BURST();
    }
    return current;
}

void updateEnchantBurst(void *data)
{
    EnchantBurst *effect = (EnchantBurst *)data;
    if ((stageSignals & EndStage) || !effect->time) {
        destroyTask((Task *)data);
        return;
    }
    if (effect->time)
        --effect->time;
    stepEnchantFlash(effect, &effect->flash);
    stepEnchantDust(effect, &effect->dust);
    drawEnchantBurst(data);
}

void drawEnchantBurst(void *data)
{
    EnchantBurst *effect = (EnchantBurst *)data;
    drawEnchantFlash(effect, &effect->flash);
    drawEnchantDust(effect, &effect->dust);
}

void stepEnchantFlash(EnchantBurst *effect, EnchantFlash *flash)
{
    switch (flash->phase) {
    case 0:
        flash->angle = 0;
        flash->speed = (randomUnit() + -0.5f) * 0.6f;
        flash->radius = 0;
        flash->alpha = 0;
        flash->life = 40;
        ++flash->phase;
        break;
    case 1:
        flash->angle = wrapAngle(flash->angle + flash->speed);
        flash->radius += 2;
        flash->alpha = (unsigned char)(flash->life * 2);
        if (flash->life)
            --flash->life;
    }
}

void stepEnchantDust(EnchantBurst *effect, EnchantDust *dust)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 30; ++i) {
        switch (dust->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = (randomUnit() + -0.5f) * 20;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 1;
            addVector(&dust->position[i], &effect->center, &delta);
            scaleXYZ(&dust->velocity[i], &delta, 0.5f);
            dust->radius[i] = randomUnit() * 5 + 2;
            dust->alpha[i] = 0;
            dust->life[i] = (short)(randomBelow(30) + 30);
            ++dust->phase[i];
            break;
        case 1:
            scaleXYZ(&dust->velocity[i], &dust->velocity[i], 0.95f);
            addVector(&dust->position[i], &dust->position[i], &dust->velocity[i]);
            dust->alpha[i] = (unsigned char)(dust->life[i] * 2);
            if (dust->life[i])
                --dust->life[i];
            else
                ++dust->phase[i];
        }
    }
}
