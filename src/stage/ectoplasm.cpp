#include "ectoplasm.h"
#include "screen.h"
#include "wind.h"

Task *createEctoplasm(Vec4 *source, short *fade, short life)
{
    Ectoplasm *current = (Ectoplasm *)createTask(updateEctoplasm, 23000, sizeof(Ectoplasm), "Ectop");
    int i;
    if (current) {
        current->alternate = drawEctoplasm;
        current->group = 17;
        current->source = source;
        current->fade = fade;
        current->size = 50;
        current->life = life;
        current->intensity = 0;
        current->glow.phase = 0;
        for (i = 0; i < 24; ++i) {
            current->orbit.phase[i] = 0;
            current->mist.phase[i] = 0;
            current->orbit.angle[i] = current->orbit.spin[i] = 0;
            current->mist.angle[i] = current->mist.spin[i] = 0;
        }
    }
    return current;
}

void updateEctoplasm(void *data)
{
    Ectoplasm *current = (Ectoplasm *)data;
    if (current->fade && *current->fade)
        current->life = 40;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    copyVector(&current->center, current->source);
    if (current->life)
        --current->life;
    if (current->intensity < 40)
        ++current->intensity;
    if (current->life < 40)
        current->intensity = current->life;
    updateEctoplasmGlow(current, &current->glow);
    updateEctoplasmOrbit(current, &current->orbit);
    updateEctoplasmMist(current, &current->mist);
}

void drawEctoplasm(void *data)
{
    Ectoplasm *current = (Ectoplasm *)data;
    drawEctoplasmGlow(current, &current->glow);
    drawEctoplasmOrbit(current, &current->orbit);
    drawEctoplasmMist(current, &current->mist);
}

void updateEctoplasmGlow(Ectoplasm *effect, EctoplasmGlow *glow)
{
    switch (glow->phase) {
    case 0:
        glow->variant = (short)randomBelow(3);
        glow->radius = 0;
        glow->alpha = 0;
        ++glow->phase;
        break;
    case 1:
        glow->variant = (short)randomBelow(3);
        glow->radius = effect->intensity;
        if (effect->life < 40)
            glow->radius = float(80 - effect->intensity);
        glow->radius *= 1.2f;
        glow->alpha = (unsigned char)(effect->intensity * 3);
        if (effect->life < 40 && effect->life >= 20)
            glow->alpha = (unsigned char)((effect->intensity - 20) * 6);
        if (effect->life < 20)
            glow->alpha = 0;
        break;
    }
    drawEctoplasmGlow(effect, glow);
}

void updateEctoplasmOrbit(Ectoplasm *effect, EctoplasmOrbit *layer)
{
    for (int i = 0; i < 24; ++i) {
        switch (layer->phase[i]) {
        case 0:
            layer->spread[i] = randomUnit() * 22.5f;
            layer->height[i] = (randomUnit() + -0.5f) * 72;
            if (effect->intensity < 40)
                layer->height[i] *= effect->intensity / 40.0f;
            layer->rise[i] = randomUnit() + -0.5f;
            layer->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            layer->spin[i] = -0.3f;
            layer->timer[i] = (short)randomBelow(40);
            layer->tile[i] = (short)randomBelow(4);
            layer->size[i] = randomUnit() * 6 + 15;
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 6);
            ++layer->phase[i];
            break;
        case 1:
            layer->rise[i] += 0.02f;
            layer->height[i] += layer->rise[i];
            layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]);
            if (layer->size[i] >= 0.3f)
                layer->size[i] -= 0.3f;
            if (layer->alpha[i] >= 6)
                layer->alpha[i] -= 6;
            if (layer->timer[i])
                --layer->timer[i];
            else if (effect->life > 40)
                layer->phase[i] = 0;
        }
        layer->radius[i] = 22.5f + layer->spread[i];
        layer->radius[i] -= layer->height[i] * layer->height[i] * 0.01f;
        if (effect->intensity < 40) {
            if (effect->life > 40)
                layer->radius[i] *= effect->intensity / 40.0f;
            else
                layer->radius[i] *= (40 - effect->intensity) / 40.0f + 1;
        }
        copyVector(&layer->position[i], &effect->center);
        layer->position[i].y += layer->height[i];
        layer->position[i].x += sine(layer->angle[i]) * layer->radius[i];
        layer->position[i].z += cosine(layer->angle[i]) * layer->radius[i];
    }
    drawEctoplasmOrbit(effect, layer);
}

void updateEctoplasmMist(Ectoplasm *effect, EctoplasmMist *layer)
{
    int i;
    Vec4 delta;
    float spread;
    for (i = 0; i < 24; ++i) {
        switch (layer->phase[i]) {
        case 0:
            spread = effect->intensity / 40.0f * 45;
            copyVector(&layer->position[i], &effect->center);
            delta.x = (randomUnit() + -0.5f) * spread;
            delta.y = (randomUnit() + -0.3f) * (spread * 0.8f);
            delta.z = (randomUnit() + -0.5f) * spread;
            delta.w = 0;
            addVector(&layer->position[i], &layer->position[i], &delta);
            layer->position[i].y -= 21;
            layer->position[i].w = 1;
            scaleXYZ(&layer->velocity[i], &delta, 0.1f);
            layer->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
            layer->spin[i] = (randomUnit() + -0.5f) * 0.3f;
            layer->timer[i] = (short)randomBelow(40);
            layer->size[i] = 54;
            layer->alpha[i] = (unsigned char)(layer->timer[i] * 6);
            layer->tile[i] = (short)randomBelow(4);
            ++layer->phase[i];
            break;
        case 1:
            scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.95f);
            layer->velocity[i].y += 0.15f;
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 0.45f);
                addVector(&layer->position[i], &layer->position[i], &delta);
            }
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]);
            if (layer->timer[i])
                --layer->timer[i];
            else if (effect->life > 40)
                layer->phase[i] = 0;
            layer->size[i] -= 1.2f;
            if (layer->alpha[i] >= 6)
                layer->alpha[i] -= 6;
            if (!(layer->timer[i] % 6))
                ++layer->tile[i];
            if (layer->tile[i] > 3)
                layer->tile[i] = 0;
        }
    }
    drawEctoplasmMist(effect, layer);
}
