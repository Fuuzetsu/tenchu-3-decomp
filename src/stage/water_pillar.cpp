#include "water_pillar.h"

Task *createWaterPillar(const Vec4 *position)
{
    WaterPillar *current = (WaterPillar *)createTask(updateWaterPillar, 23100, sizeof(WaterPillar), "Piller");
    int i;
    if (current) {
        current->alternate = drawWaterPillar;
        current->group = 17;
        copyVector(&current->center, position);
        current->unused30 = 0;
        current->life = 80;
        for (i = 0; i < 32; ++i)
            current->jets.phase[i] = 0;
        for (i = 0; i < 32; ++i)
            current->spray.phase[i] = 0;
    }
    createPillarRings(position);
    return current;
}

void updateWaterPillar(void *data)
{
    WaterPillar *current = (WaterPillar *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    updatePillarJets(current, &current->jets);
    updatePillarSpray(current, &current->spray);
    drawWaterPillar(data);
    if (current->life)
        --current->life;
}

void drawWaterPillar(void *data)
{
    WaterPillar *current = (WaterPillar *)data;
    drawPillarJets(current, &current->jets);
    drawPillarSpray(current, &current->spray);
}

void updatePillarJets(WaterPillar *pillar, PillarJets *jets)
{
    int i;
    Vec4 offset;
    float range, angle;
    for (i = 0; i < 32; ++i) {
        switch (jets->phase[i]) {
        case 0:
            range = randomUnit() * 200;
            angle = (randomUnit() + -0.5f) * 6.2831855f;
            offset.x = sine(angle) * range;
            offset.y = 50;
            offset.z = cosine(angle) * range;
            offset.w = 0;
            addVector(&jets->position[i], &offset, &pillar->center);
            copyVector(&jets->base[i], &jets->position[i]);
            zeroVector(&jets->velocity[i]);
            jets->velocity[i].y = -(400 - range) * 0.07f;
            jets->tile[i] = (short)randomBelow(4);
            jets->size[i] = randomUnit() * 20 + 60;
            jets->timer[i] = (short)randomBelow(50);
            ++jets->phase[i];
            break;
        case 1:
            if (jets->velocity[i].y < -0.6f)
                jets->velocity[i].y += 0.6f;
            addVector(&jets->position[i], &jets->position[i], &jets->velocity[i]);
            jets->position[i].y -= 4;
            jets->size[i] += 2;
            jets->alpha[i] = (unsigned char)(jets->timer[i] * 2);
            if (jets->timer[i])
                --jets->timer[i];
            else if (pillar->life > 50)
                jets->phase[i] = 0;
        }
    }
}

void drawPillarJets(WaterPillar *pillar, PillarJets *jets)
{
    renderPillarJets(pillar, jets);
}

void updatePillarSpray(WaterPillar *pillar, PillarSpray *spray)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 32; ++i) {
        switch (spray->phase[i]) {
        case 0:
            copyVector(&spray->position[i], &pillar->center);
            drift.x = (randomUnit() + -0.5f) * 200;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * 200;
            drift.w = 0;
            addVector(&spray->position[i], &spray->position[i], &drift);
            scaleXYZ(&spray->velocity[i], &drift, 0.1f);
            spray->velocity[i].y -= (randomUnit() + 0.5f) * 4;
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = randomUnit() * 30 + 30;
            spray->timer[i] = (short)randomBelow(60);
            ++spray->phase[i];
            break;
        case 1:
            spray->velocity[i].y += 0.2f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            if (!(spray->timer[i] % 15) && spray->tile[i] < 3)
                ++spray->tile[i];
            spray->size[i] += 1;
            spray->alpha[i] = (unsigned char)(spray->timer[i] * 2);
            if (spray->timer[i])
                --spray->timer[i];
            else if (pillar->life >= 60)
                spray->phase[i] = 0;
        }
    }
}

void drawPillarSpray(WaterPillar *pillar, PillarSpray *spray)
{
    renderPillarSpray(pillar, spray);
}
