#include "screen.h"
#include "stage_dust.h"
#include "surface_effects.h"

void createGroundDust(Vec4 *position)
{
    GroundDust *dust;
    if (waterRegion(position, 0))
        return;
    switch (currentStage) {
    case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 30:
        dust = (GroundDust *)createTask(updateGroundDust, 23000, sizeof(GroundDust), "GDust");
        if (dust) {
            dust->alternate = drawGroundDust;
            dust->group = 17;
            position->w = 1;
            copyVector(&dust->center, position);
            dust->life = 40;
            dust->phase = 0;
        }
    }
}

void createGroundDust2(Vec4 *position)
{
    GroundDust *dust;
    if (gameFlags & SplitScreen)
        return;
    if (waterRegion(position, 0))
        return;
    if (currentStage == 1)
        return;
    dust = (GroundDust *)createTask(updateGroundDust, 23000, sizeof(GroundDust), "GDst2");
    if (dust) {
        dust->alternate = drawGroundDust;
        dust->group = 17;
        position->w = 1;
        copyVector(&dust->center, position);
        dust->life = 40;
        dust->phase = 0;
    }
}

void updateGroundDust(void *task)
{
    GroundDust *spray = (GroundDust *)task;
    int i;
    if ((stageSignals & EndStage) || !spray->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (spray->phase) {
    case 0:
        for (i = 0; i < 10; ++i) {
            copyVector(&spray->position[i], &spray->center);
            spray->position[i].x += (randomUnit() + -0.5f) * 5;
            spray->position[i].z += (randomUnit() + -0.5f) * 5;
            subtractVector(&spray->velocity[i], &spray->position[i], &spray->center);
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = 38;
            spray->alpha[i] = (unsigned char)(randomBelow(10) + 20);
        }
        ++spray->phase;
        break;
    case 1:
        for (i = 0; i < 10; ++i) {
            spray->velocity[i].y -= 0.01f;
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            if (!(spray->life % 10)) {
                spray->tile[i] = (short)(spray->tile[i] + 1);
                if (spray->tile[i] > 3)
                    spray->tile[i] = 0;
            }
            spray->size[i] += 1;
            if (spray->alpha[i] >= 1)
                spray->alpha[i] -= 1;
        }
        drawGroundDust(task);
    }
    if (spray->life)
        --spray->life;
}

void drawGroundDust(void *task)
{
    GroundDust *dust = (GroundDust *)task;
    if (!dust->phase)
        return;
    renderGroundDust(dust);
}
