#include "block_pool.h"
#include "pool_area.h"
#include "view.h"
#include "waterfall.h"

CascadeStream *createCascadeStream(const Vec4 *source, const Vec4 *velocity, float spread, float height)
{
    CascadeStream *current;
    float toPool;
    int i;
    float fallSpeed = velocity->y;
    toPool = height;
    for (i = 2; i < 100; ++i) {
        fallSpeed += 0.1f;
        toPool -= fallSpeed;
        if (toPool <= 0)
            break;
    }
    current = (CascadeStream *)createTask(updateCascadeStream, 23000, sizeof(CascadeStream), "fallP");
    if (current) {
        if (currentStage == 4)
            current->areaMask = stage4EffectMask(source);
        else
            current->areaMask = 0;
        current->alternate = drawCascadeStream;
        current->group = 17;
        copyVector(&current->center, source);
        copyVector(&current->flow, velocity);
        current->rows = (short)(i / 5 + 2);
        current->spread = spread;
        resourcePool.allocate((void **)&current->points, current->rows * sizeof(Vec4) * 3);
        current->phase = 0;
    }
    return current;
}

void updateCascadeStream(void *data)
{
    float z;
    Vec4 streamA, streamB, streamC;
    float x;
    int sample;
    CascadeStream *current = (CascadeStream *)data;
    if ((stageSignals & EndStage) || !current->points) {
        if (current->points)
            resourcePool.release((void **)&current->points);
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 5500) {
        switch (current->phase) {
        case 0:
            copyVector(&current->points[0], &current->center);
            copyVector(&current->points[1], &current->center);
            copyVector(&current->points[2], &current->center);
            // The first two points straddle the flow. The third forms the back of the sheet.
            z = current->flow.z * 0.2f;
            x = current->flow.x * 0.2f;
            current->points[0].x -= z;
            current->points[0].z += x;
            current->points[1].x += z;
            current->points[1].z -= x;
            current->points[2].x += x;
            current->points[2].z += z;
            copyVector(&streamA, &current->points[0]);
            copyVector(&streamB, &current->points[1]);
            copyVector(&streamC, &current->points[2]);
            for (sample = 1; sample < current->rows * 5; ++sample) {
                current->flow.y += 0.1f;
                current->flow.x *= 0.95f;
                current->flow.z *= 0.95f;
                z *= 0.95f;
                x *= 0.95f;
                addVector(&streamA, &streamA, &current->flow);
                addVector(&streamB, &streamB, &current->flow);
                addVector(&streamC, &streamC, &current->flow);
                streamA.x -= z;
                streamA.z += x;
                streamB.x += z;
                streamB.z -= x;
                streamC.x -= x;
                streamC.z -= z;
                // The final step replaces the regular sample in the last row.
                if (sample == current->rows * 5 - 1) {
                    copyVector(&current->points[current->rows * 3 - 3], &streamA);
                    copyVector(&current->points[current->rows * 3 - 2], &streamB);
                    copyVector(&current->points[current->rows * 3 - 1], &streamC);
                    break;
                }
                if (sample % 5)
                    continue;
                copyVector(&current->points[sample / 5 * 3], &streamA);
                copyVector(&current->points[sample / 5 * 3 + 1], &streamB);
                copyVector(&current->points[sample / 5 * 3 + 2], &streamC);
            }
            current->scroll = randomUnit() * 128;
            ++current->phase;
            break;
        case 1:
            current->scroll -= randomUnit() * 0.5f + 1.2f;
            if (current->scroll <= 128)
                current->scroll += 128;
        }
        drawCascadeStream(data);
    }
}

void drawCascadeStream(void *data)
{
    CascadeStream *current = (CascadeStream *)data;
    int i;
    CHECK_POOL_AREA(current);
    if (!current->phase)
        return;
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 5500) {
        for (i = 0; i < current->rows - 1; ++i) {
            drawCascadeFace(current, &current->points[i * 3], &current->points[i * 3 + 1], i * 3, 0);
            drawCascadeFace(current, &current->points[i * 3 + 2], &current->points[i * 3], i * 3, 1);
            drawCascadeFace(current, &current->points[i * 3 + 2], &current->points[i * 3 + 1], i * 3, 2);
        }
    }
}
