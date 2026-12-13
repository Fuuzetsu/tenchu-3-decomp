#include "block_pool.h"
#include "linkage.h"
#include "waterfall.h"

DATA_SECTION Vec4 waterfallSource = {7501, -44, -8344.7f, 1};

FallStream *createFallStream()
{
    FallStream *fall = (FallStream *)createTask(updateFallStream, 23000, sizeof(FallStream), "Fpl26");
    int r, frame, extra;
    float distance, speed;
    if (fall) {
        fall->alternate = drawFallStream;
        fall->group = 17;
        distance = speed = 0;
        for (r = 0; r < 200; ++r) {
            for (frame = 0; frame < 3; ++frame) {
                speed += 0.2f;
                distance += speed;
            }
            if (distance > 14127.3f)
                break;
        }
        extra = truncateFloat(10);
        fall->rows = (short)(r + extra + 1);
        resourcePool.allocate((void **)&fall->path, fall->rows * sizeof(Vec4));
        resourcePool.allocate((void **)&fall->width, fall->rows * sizeof(float));
        speed = 0;
        copyVector(&fall->path[0], &waterfallSource);
        fall->path[0].z -= extra * 50.0f;
        fall->width[0] = 150;
        for (r = 1; r < fall->rows; ++r) {
            copyVector(&fall->path[r], &fall->path[r - 1]);
            if (r < extra) {
                fall->path[r].z += 50;
                fall->width[r] = 150;
            } else {
                for (frame = 0; frame < 3; ++frame) {
                    speed += 0.2f;
                    fall->path[r].y += speed;
                    fall->path[r].z += 6.6f;
                }
                fall->width[r] = fall->width[r - 1] + 2;
            }
        }
        fall->period = randomUnit() * 5 + 15;
        fall->wave[0] = 0;
        fall->wave[1] = fall->period * 0.5f;
        fall->phase = 0;
        for (r = 0; r < 200; ++r) {
            fall->spray.timer[r] = (short)(r % 100);
            fall->spray.phase[r] = 0;
        }
    }
    return fall;
}

void updateFallStream(void *data)
{
    FallStream *current = (FallStream *)data;
    if ((stageSignals & EndStage) || !current->path) {
        resourcePool.release((void **)&current->path);
        resourcePool.release((void **)&current->width);
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        current->scroll[0] = 0;
        current->scroll[1] = 0;
        ++current->phase;
        break;
    case 1:
        current->scroll[0] -= 8;
        if (current->scroll[0] <= 0)
            current->scroll[0] += 256;
        current->scroll[1] -= 4;
        if (current->scroll[1] <= 0)
            current->scroll[1] += 256;
        current->wave[0] += 1;
        if (current->wave[0] >= current->period)
            current->wave[0] -= current->period;
        current->wave[1] += 1;
        if (current->wave[1] >= current->period)
            current->wave[1] -= current->period;
    }
    updateStreamSpray(current, &current->spray);
    drawFallStream(data);
}

void drawFallStream(void *data)
{
    FallStream *current = (FallStream *)data;
    renderFallStream(current, 1);
    renderFallStream(current, 0);
    drawStreamSpray(current, &current->spray);
}

void updateStreamSpray(FallStream *fall, StreamSpray *spray)
{
    int i, row;
    for (i = 0; i < 200; ++i) {
        switch (spray->phase[i]) {
        case 0:
            row = randomBelow(fall->rows - 20) + 19;
            copyVector(&spray->position[i], &fall->path[row]);
            spray->position[i].x += (randomUnit() + -0.5f) * 500;
            subtractVector(&spray->velocity[i], &fall->path[row + 1], &fall->path[row]);
            scaleXYZ(&spray->velocity[i], &spray->velocity[i], 0.01f);
            spray->size[i] = randomUnit() * 10 + 10 + row * 0.5f;
            ++spray->phase[i];
            break;
        case 1:
            addVector(&spray->position[i], &spray->position[i], &spray->velocity[i]);
            spray->size[i] += 2;
            if (spray->timer[i] < 50)
                spray->alpha[i] = (unsigned char)(spray->timer[i] / 2);
            else
                spray->alpha[i] = (unsigned char)((100 - spray->timer[i]) / 2);
            if (spray->timer[i])
                --spray->timer[i];
            else {
                spray->timer[i] = 100;
                spray->phase[i] = 0;
            }
        }
    }
}

void drawStreamSpray(FallStream *fall, StreamSpray *spray)
{
    renderStreamSpray(fall, spray, 0);
}
