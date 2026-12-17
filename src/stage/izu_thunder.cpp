#include "screen.h"
#include "stage.h"
#include "thunder.h"

Task *createIzuThunder(const Vec4 *position)
{
    IzuThunder *current = (IzuThunder *)createTask(updateIzuThunder, 23000, sizeof(IzuThunder), "IZthu");
    if (current) {
        current->alternate = drawIzuThunder;
        current->group = 17;
        copyVector(&current->points[0], position);
        copyVector(&current->points[29], &current->points[0]);
        current->points[29].y -= 900;
        current->spread = 30;
        current->startJitter = 1;
        current->endJitter = (short)(randomBelow(10) + 1);
        current->life = 26;
    }
    return current;
}

void updateIzuThunder(void *data)
{
    IzuThunder *current = (IzuThunder *)data;
    int i;
    float stepX, stepZ;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    if (randomUnit() < 0.5f)
        stepX = -1;
    else
        stepX = 1;
    if (randomUnit() < 0.5f)
        stepZ = -1;
    else
        stepZ = 1;
    for (i = 1; i < 29; ++i) {
        if (i == 15) {
            stepX *= -1;
            stepZ *= -1;
        }
        copyVector(&current->points[i], &current->points[i - 1]);
        current->points[i].x += randomUnit() * current->spread * stepX;
        current->points[i].z += randomUnit() * current->spread * stepZ;
        current->points[i].y -= randomUnit() * 20 + 10;
    }
    if (current->spread > 4)
        current->spread *= 0.6f;
    if (current->life)
        --current->life;
    drawIzuThunder(data);
}

void drawIzuThunder(void *data)
{
    IzuThunder *current = (IzuThunder *)data;
    int i;
    if (current->life < 14 && current->life >= 10)
        drawScreenQuad(0xffffff, 0x80ffffff, 1, 1);
    if (current->life > 0) {
        for (i = 0; i < 29; ++i) {
            drawIzuSegment(current, i);
            drawIzuGlow(current, i);
        }
    }
}
