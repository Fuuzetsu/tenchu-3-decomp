#include "mission_event.h"
#include "stage9_boss.h"
#include "stage_callbacks.h"
#include "stage_scenery.h"

void createMayuSpark(const Vec4 *center)
{
    MayuSpark *current = (MayuSpark *)createTask(updateMayuSpark, 23000, sizeof(MayuSpark), "MAYUSPARK");
    int i;
    if (current) {
        current->alternate = drawMayuSpark;
        current->group = 17;
        copyVector(&current->center, center);
        for (i = 0; i < 4; ++i)
            current->phase[i] = 0;
    }
}

void updateMayuSpark(void *data)
{
    MayuSpark *current = (MayuSpark *)data;
    int i, j;
    Vec4 delta;
    if (stageSignals & EndStage) {
        destroyTask(current);
        return;
    }
    if ((missionFlags & SceneRunning) || getStageSwapCount())
        return;
    for (i = 0; i < 4; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 200;
            delta.y = (randomUnit() + -0.5f) * 200;
            delta.z = randomUnit() * -100;
            delta.w = 0;
            addVector(&current->point[i][0], &current->center, &delta);
            subtractPosition(&current->velocity[i], &current->point[i][0], &current->center);
            normalizeXYZ(&current->velocity[i]);
            scaleXYZ(&current->velocity[i], &current->velocity[i], randomUnit() * 64);
            for (j = 1; j < 12; ++j) {
                addVector(&current->point[i][j], &current->point[i][j - 1], &current->velocity[i]);
                delta.x = (randomUnit() + -0.5f) * 32;
                delta.y = (randomUnit() + -0.5f) * 32;
                delta.z = (randomUnit() + -0.5f) * 32;
                delta.w = 0;
                addVector(&current->point[i][j], &current->point[i][j], &delta);
            }
            for (j = 0; j < 12; ++j)
                current->width[i][j] = 4;
            current->life[i] = (unsigned char)(randomBelow(6) + 6);
            ++current->phase[i];
            break;
        case 1:
            for (j = 11; j > 0; --j)
                copyVector(&current->point[i][j], &current->point[i][j - 1]);
            delta.x = (randomUnit() + -0.5f) * 32;
            delta.y = (randomUnit() + -0.5f) * 32;
            delta.z = (randomUnit() + -0.5f) * 32;
            delta.w = 0;
            addVector(&current->point[i][0], &current->point[i][0], &current->velocity[i]);
            addVector(&current->point[i][0], &current->point[i][0], &delta);
            for (j = 1; j < 11; ++j)
                current->width[i][j] = randomUnit() + 12;
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
        }
    }
    drawMayuSpark(current);
}

void drawMayuSpark(void *data)
{
    MayuSpark *bolt = (MayuSpark *)data;
    if (sceneryEventIndex() < 2)
        return;
    drawMayuPoints(bolt);
    drawMayuLines(bolt);
}
