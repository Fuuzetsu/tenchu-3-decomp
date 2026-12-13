#include "kim_to.h"
#include "screen.h"

extern int effectViewIndex;

Tornado *createTornado(const Vec4 *source, const Vec4 *rotation, short *stop)
{
    Tornado *current = (Tornado *)createTask(updateTornado, 23000, sizeof(Tornado), "Tornado");
    int i;
    if (current) {
        current->alternate = drawTornado;
        current->group = 17;
        current->source = source;
        copyVector(&current->rotation, rotation);
        current->stop = stop;
        for (i = 0; i < 12; ++i) {
            copyVector(&current->center[i], source);
            current->angle[i] = 0;
            current->spin[i] = 0;
            current->phase[i] = 0;
        }
        current->timer = 30;
    }
    return current;
}

void updateTornado(void *data)
{
    Tornado *current = (Tornado *)data;
    int i, j;
    if ((stageSignals & EndStage) || !current->timer || *current->stop) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 12; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->center[i], current->source);
            current->radius[i] = randomUnit() * 30 + 150;
            current->growth[i] = 0.1f;
            current->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            current->spin[i] = (randomUnit() + -0.5f) * 0.4f;
            if (current->spin[i] >= 0)
                current->spin[i] += 0.4f;
            else
                current->spin[i] -= 0.4f;
            current->life[i] = (short)randomBelow(30);
            current->halfLife[i] = (short)(current->life[i] / 2);
            copyVector(&current->outer[i][0], &current->center[i]);
            current->outer[i][0].y -= (30 - current->life[i]) * 4.0f * 3;
            current->radius[i] *= (30 - current->life[i]) * 4.0f * 3 / 160;
            current->outer[i][0].x += sine(current->angle[i]) * current->radius[i];
            current->outer[i][0].z += cosine(current->angle[i]) * current->radius[i];
            for (j = 1; j < 12; ++j)
                copyVector(&current->outer[i][j], &current->outer[i][0]);
            current->height[i] = randomUnit() * 30 + 20;
            for (j = 0; j < 12; ++j) {
                copyVector(&current->inner[i][j], &current->outer[i][j]);
                current->inner[i][j].y += current->height[i];
            }
            current->alpha[i] = 0;
            ++current->phase[i];
            break;
        case 1:
            for (j = 11; j > 0; --j)
                copyVector(&current->outer[i][j], &current->outer[i][j - 1]);
            current->growth[i] += 0.1f;
            current->radius[i] += current->growth[i];
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
            current->outer[i][0].x = current->center[i].x + sine(current->angle[i]) * current->radius[i];
            current->outer[i][0].z = current->center[i].z + cosine(current->angle[i]) * current->radius[i];
            current->outer[i][0].y -= 4;
            for (j = 0; j < 12; ++j) {
                copyVector(&current->inner[i][j], &current->outer[i][j]);
                current->inner[i][j].x -= (current->inner[i][j].x - current->center[i].x) * 0.2f;
                current->inner[i][j].z -= (current->inner[i][j].z - current->center[i].z) * 0.2f;
                current->inner[i][j].y += current->height[i];
            }
            if (current->life[i])
                --current->life[i];
            else if (current->timer >= 30)
                current->phase[i] = 0;
            if (current->life[i] >= current->halfLife[i])
                current->alpha[i] = float((current->halfLife[i] * 2 - current->life[i]) * 9);
            else
                current->alpha[i] = current->life[i] * 9.0f;
        }
    }
    drawTornado(data);
    if (*current->stop && current->timer)
        --current->timer;
}

void drawTornado(void *data)
{
    Tornado *current = (Tornado *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderTornado(current);
    }
}
