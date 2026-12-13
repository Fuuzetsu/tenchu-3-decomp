#include "packet_api.h"
#include "screen.h"
#include "stage_dust.h"

Task *createColoredDust(Vec4 *position, unsigned color)
{
    ColoredDust *spray = (ColoredDust *)createTask(updateColoredDust, 23000, sizeof(ColoredDust), "SDust");
    int i;
    if (spray) {
        spray->alternate = drawColoredDust;
        spray->group = 17;
        copyVector(&spray->center, position);
        spray->color = color;
        for (i = 0; i < 30; ++i) {
            spray->angle[i] = 0;
            spray->spin[i] = 0;
            spray->phase[i] = 0;
        }
        spray->life = 120;
    }
    return spray;
}

void updateColoredDust(void *task)
{
    ColoredDust *spray = (ColoredDust *)task;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !spray->life) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 30; ++i) {
        switch (spray->phase[i]) {
        case 0:
            copyVector(&spray->position[i], &spray->center);
            delta.x = (randomUnit() + -0.5f) * 100;
            delta.y = 0;
            delta.z = (randomUnit() + -0.5f) * 100;
            delta.w = 0;
            scaleXYZ(&spray->velocity[i], &delta, 0.3f);
            spray->velocity[i].y -= randomUnit() * 2 + 2;
            spray->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            spray->spin[i] = (randomUnit() + -0.5f) * 0.04f;
            spray->remaining[i] = (short)randomBelow(spray->life);
            spray->tile[i] = (short)randomBelow(4);
            spray->size[i] = randomUnit() * 90 + 90;
            ++spray->phase[i];
            break;
        case 1:
            spray->velocity[i].y -= 0.1f;
            scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.9f);
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            spray->angle[i] = wrapAngle(spray->angle[i] + spray->spin[i]);
            if (spray->remaining[i])
                --spray->remaining[i];
            else if (spray->life > 90)
                spray->phase[i] = 0;
            spray->size[i] += 0.5f;
            spray->alpha[i] = (unsigned char)(spray->remaining[i] / 4);
        }
    }
    if (spray->life)
        --spray->life;
    drawColoredDust(task);
}

void drawColoredDust(void *task)
{
    ColoredDust *effect = (ColoredDust *)task;
    int numScreens = 1;
    int screen;
    if (gameFlags & SplitScreen)
        packetCursor = passPacket(packetCursor, 1);
    for (screen = 0; screen < numScreens; ++screen)
        renderColoredDust(effect, screen);
}
