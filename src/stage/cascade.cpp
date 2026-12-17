#include "character.h"
#include "pool_area.h"
#include "stage_resources.h"
#include "view.h"
#include "waterfall.h"

#define CASCADE_ORIGIN(xPos, yPos, zPos) \
    origin.x = xPos; \
    origin.y = yPos; \
    origin.z = zPos; \
    origin.w = 1
#define START_CASCADE(dx, dy, dz, height) \
    flow.x = dx; \
    flow.y = dy; \
    flow.z = dz; \
    flow.w = 0; \
    createCascade(&origin, &flow, 10, height)

void startStage4Waterfalls()
{
    Vec4 flow, origin;
    CASCADE_ORIGIN(2500, -5330, -16611);
    origin.y -= 1555;
    START_CASCADE(0, 20, -30, 1555);

    // Three sheets leave the same lip with slightly different velocities.
    CASCADE_ORIGIN(5038, -5330, -19903);
    origin.y -= 1537;
    START_CASCADE(-30, 20, 30, 1537);
    CASCADE_ORIGIN(5038, -5330, -19903);
    origin.y -= 1537;
    START_CASCADE(-40, 20, 30, 1537);
    CASCADE_ORIGIN(5038, -5330, -19903);
    origin.y -= 1537;
    START_CASCADE(-30, 20, 40, 1537);

    if (stageLayout == Ayame) {
        CASCADE_ORIGIN(12052, -3568, -6783);
        origin.y -= 3169;
        START_CASCADE(-27, 25, 0, 3169);
    }
}

void startStage6Waterfalls()
{
    Vec4 flow, origin;
    CASCADE_ORIGIN(8142, -2304, -10656);
    START_CASCADE(0, 10, 20, 2155);
    CASCADE_ORIGIN(7397, -2304, -10656);
    START_CASCADE(0, 10, 20, 2155);
}

Cascade *createCascade(const Vec4 *source, const Vec4 *velocity, float spread, float height)
{
    float yVelocity, travelZ, speedX;
    Vec4 end;
    float vz;
    int i;
    float x, toPool;
    Cascade *current;
    x = 0;
    travelZ = 0;
    copyVector(&end, source);
    end.y += height - 1;
    speedX = velocity->x;
    vz = velocity->z;
    yVelocity = velocity->y;
    toPool = height;
    // Estimate the horizontal offset at impact before starting the pool effects.
    for (i = 0; i < 100; ++i) {
        x += speedX;
        travelZ += vz;
        speedX *= 0.95f;
        vz *= 0.95f;
        if (speedX < 0.01f && speedX > -0.01f && vz < 0.01f && vz > -0.01f)
            break;
        toPool -= yVelocity;
        yVelocity += 0.1f;
        if (toPool <= 0)
            break;
    }
    end.x += x;
    end.z += travelZ;
    current = 0;
    createPoolMist(&end);
    createPoolSpray(&end);
    current = (Cascade *)createTask(updateCascade, 23000, sizeof(Cascade), "fall");
    if (current) {
        if (currentStage == 4)
            current->areaMask = stage4EffectMask(source);
        else
            current->areaMask = 0;
        current->alternate = drawCascade;
        current->group = 17;
        copyVector(&current->center, source);
        copyVector(&current->flow, velocity);
        current->spread = spread;
        current->drop = height;
        for (i = 0; i < 15; ++i)
            current->phase[i] = 0;
        createPoolRipples(&end);
        createPoolRings(&end);
    }
    createCascadeStream(source, velocity, spread, height);
    return current;
}

void updateCascade(void *data)
{
    Cascade *current = (Cascade *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 5500) {
        for (i = 0; i < 15; ++i) {
            switch (current->phase[i]) {
            case 0:
                copyVector(&current->position[i], &current->center);
                current->position[i].x += randomUnit() * current->spread;
                current->position[i].z += randomUnit() * current->spread;
                current->position[i].w = 1;
                copyVector(&current->velocity[i], &current->flow);
                current->velocity[i].x += (randomUnit() + -0.5f) * current->spread;
                current->velocity[i].z += (randomUnit() + -0.5f) * current->spread;
                current->velocity[i].y += (randomUnit() + -0.5f) * 4;
                current->velocity[i].w = 0;
                current->size[i] = 50;
                current->delay[i] = 0;
                ++current->phase[i];
                break;
            case 1:
                current->velocity[i].y += 0.1f;
                current->velocity[i].x *= 0.95f;
                current->velocity[i].z *= 0.95f;
                addVector(&current->position[i], &current->position[i], &current->velocity[i]);
                current->size[i] += 2;
                if (current->position[i].y - current->center.y > current->drop)
                    current->phase[i] = 0;
            }
            if (current->delay[i])
                --current->delay[i];
        }
        drawCascade(data);
    }
}

void drawCascade(void *data)
{
    Cascade *current = (Cascade *)data;
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 5500)
        renderCascade(current);
}
