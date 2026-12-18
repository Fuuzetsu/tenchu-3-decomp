#include "stage_props.h"
#include "packet_api.h"

void submitPropDust(const PropDust *dust, int index);
void submitPropChips(PropChips *effect);

void updatePropDust(void *task)
{
    PropDust *puffs = (PropDust *)task;
    int i;
    PropDust *item;
    switch (puffs->phase) {
    case 0:
        for (i = 0; i < 30; ++i) {
            item = &puffs[i];
            copyVector(&item->point, &puffs->position);
            item->point.y -= 50.0f;
            item->velocity.x = (randomUnit() + -0.5f) * 20.0f;
            item->velocity.y = (randomUnit() + -0.8f) * 20.0f;
            item->velocity.z = (randomUnit() + -0.5f) * 20.0f;
            item->velocity.w = 0.0f;
            item->frames = 60;
            item->alpha = 128;
        }
        ++puffs->phase;
        break;
    case 1:
        for (i = 0; i < 30; ++i) {
            item = &puffs[i];
            item->velocity.y += 0.4f;
            addDisplacement(&item->point, &item->point, &item->velocity);
            if (item->alpha > 2)
                item->alpha -= 2;
        }
        drawPropDust(task);
    }
    for (i = 0; i < 30; ++i) {
        if (puffs[i].frames > 0)
            --puffs[i].frames;
    }
    if (!puffs[29].frames)
        destroyTask(puffs);
}

void drawPropDust(void *task)
{
    PropDust *puffs = (PropDust *)task;
    int i;
    if (!puffs->phase)
        return;
    for (i = 0; i < 30; ++i)
        submitPropDust(&puffs[i], i);
}

void updatePropChips(void *task)
{
    PropChips *effect = (PropChips *)task;
    int j;
    switch (effect->phase) {
    case 0:
        for (j = 0; j < 20; ++j) {
            effect->positions[j].y -= 50.0f;
            effect->positions[j].w = 1.0f;
            effect->triangle[j][0].z = -randomUnit() * 3.0f - 1.0f;
            effect->triangle[j][1].x = -randomUnit() * 3.0f - 1.0f;
            effect->triangle[j][1].z = randomUnit() * 3.0f + 1.0f;
            effect->triangle[j][2].x = randomUnit() * 3.0f + 1.0f;
            effect->triangle[j][2].z = randomUnit() * 3.0f + 1.0f;
            effect->triangle[j][0].x = 0.0f;
            effect->triangle[j][2].y = 0.0f;
            effect->triangle[j][1].y = 0.0f;
            effect->triangle[j][0].y = 0.0f;
            effect->velocity[j].x = (randomUnit() + -0.5f) * 15.0f;
            effect->velocity[j].y = (randomUnit() + -0.8f) * 15.0f;
            effect->velocity[j].z = (randomUnit() + -0.5f) * 15.0f;
            effect->velocity[j].w = 0.0f;
            effect->direction[j].x = randomUnit() + -0.5f;
            effect->direction[j].y = randomUnit() + -0.5f;
            effect->direction[j].z = randomUnit() + -0.5f;
            effect->direction[j].w = 1.0f;
            effect->spin[j].x = (randomUnit() + -0.5f) * 0.01f;
            effect->spin[j].y = (randomUnit() + -0.5f) * 0.01f;
            effect->spin[j].z = (randomUnit() + -0.5f) * 0.01f;
            effect->spin[j].w = 0.0f;
            effect->alpha[j] = 128;
            effect->frames[j] = 60;
        }
        ++effect->phase;
        break;
    case 1:
        for (j = 0; j < 20; ++j) {
            effect->velocity[j].y += 0.4f;
            addVector(&effect->positions[j], &effect->positions[j], &effect->velocity[j]);
            effect->direction[j].x += wrapAngle(effect->direction[j].x + effect->spin[j].x);
            effect->direction[j].y += wrapAngle(effect->direction[j].y + effect->spin[j].y);
            effect->direction[j].z += wrapAngle(effect->direction[j].z + effect->spin[j].z);
            effect->spin[j].x += (randomUnit() + -0.5f) * 0.01f;
            effect->spin[j].y += (randomUnit() + -0.5f) * 0.01f;
            effect->spin[j].z += (randomUnit() + -0.5f) * 0.01f;
            if (effect->alpha[j] > 2)
                effect->alpha[j] -= 2;
            if (effect->frames[j] > 0)
                --effect->frames[j];
        }
        drawPropChips(task);
    }
    // This request is unconditional, even in the initialization phase.
    destroyTask(effect);
}

void drawPropChips(void *task)
{
    PropChips *effect = (PropChips *)task;
    if (!effect->phase)
        return;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    submitPropChips(effect);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 0);
}
