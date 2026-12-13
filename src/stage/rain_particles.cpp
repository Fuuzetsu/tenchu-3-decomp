#include "stage_rain.h"
#include "terrain.h"
#include "wind.h"

void updateRainStreaks(StageRain *rain, RainStreaks *streaks)
{
    int drop;
    Vec4 drift;
    for (drop = 0; drop < 32; ++drop) {
        switch (streaks->state[drop]) {
        case 0:
            copyVector(&streaks->lines[drop][RainHead], &rain->center);
            streaks->lines[drop][RainHead].x += (randomUnit() + -0.5f) * 640.0f;
            streaks->lines[drop][RainHead].z += (randomUnit() + -0.5f) * 640.0f;
            streaks->lines[drop][RainHead].y -= randomUnit() * 320.0f;
            copyVector(&streaks->lines[drop][RainTail], &streaks->lines[drop][RainHead]);
            streaks->speed[drop] = 70.0f;
            ++streaks->state[drop];
            break;
        case 1:
            if (stageWind)
                scaleXYZ(&drift, &stageWind->velocity, 10.0f);
            else
                zeroVector(&drift);
            streaks->lines[drop][RainTail].y = streaks->lines[drop][RainHead].y - streaks->speed[drop];
            // This subtraction replaces all three coordinates, including tail Y.
            subtractVector(&streaks->lines[drop][RainTail], &streaks->lines[drop][RainHead], &drift);
            streaks->lines[drop][RainHead].y += streaks->speed[drop];
            addVector(&streaks->lines[drop][RainHead], &streaks->lines[drop][RainHead], &drift);
            if (distanceXYZ(&streaks->lines[drop][RainHead], &rain->center) > 400.0f)
                streaks->state[drop] = 0;
            break;
        }
    }
    drawRainStreaks(rain, streaks);
}

void updateRainMist(StageRain *rain, RainMist *mist)
{
    int drop;
    Vec4 drift;
    for (drop = 0; drop < 16; ++drop) {
        switch (mist->state[drop]) {
        case 0:
            copyVector(&mist->position[drop], &rain->center);
            mist->position[drop].x += (randomUnit() + -0.5f) * 384.0f;
            mist->position[drop].z += (randomUnit() + -0.5f) * 384.0f;
            mist->position[drop].y += (randomUnit() + -0.5f) * 384.0f;
            mist->speed[drop] = 1.0f;
            mist->size[drop] = 150.0f;
            ++mist->state[drop];
            break;
        case 1:
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 7.0f);
                addVector(&mist->position[drop], &mist->position[drop], &drift);
            }
            mist->position[drop].y += mist->speed[drop];
            if (distanceXYZ(&mist->position[drop], &rain->center) > 240.0f) {
                subtractVector(&drift, &mist->position[drop], &rain->center);
                addVector(&mist->position[drop], &rain->center, &drift);
                mist->state[drop] = 0;
            }
            break;
        }
    }
    drawRainMist(rain, mist);
}

void updateRainLeaves(StageRain *rain, RainLeaves *leaves)
{
    float alpha;
    int i;
    Vec4 drift;
    float depth;
    switch (leaves->state) {
    case 0:
        for (i = 0; i < 5; ++i) {
            leaves->position[i].x = rain->center.x + (randomUnit() + -0.5f) * 1000.0f;
            leaves->position[i].z = rain->center.z + (randomUnit() + -0.5f) * 1000.0f;
            leaves->position[i].y = rain->center.y - randomUnit() * 500.0f;
            leaves->position[i].w = 1.0f;
            leaves->rotation[i].x = leaves->rotation[i].y = leaves->rotation[i].z = leaves->rotation[i].w = 0.0f;
            leaves->spin[i].x = leaves->spin[i].y = leaves->spin[i].z = leaves->spin[i].w = 0.0f;
        }
        ++leaves->state;
        break;
    case 1:
        for (i = 0; i < 5; ++i) {
            if (stageWind) {
                scaleXYZ(&drift, &stageWind->velocity, 10.0f);
                addVector(&leaves->position[i], &leaves->position[i], &drift);
            }
            leaves->spin[i].x = randomUnit() + -0.5f;
            leaves->spin[i].y = randomUnit() + -0.5f;
            leaves->spin[i].z = randomUnit() + -0.5f;
            leaves->rotation[i].x = wrapAngle(leaves->rotation[i].x + leaves->spin[i].x);
            leaves->rotation[i].y = wrapAngle(leaves->rotation[i].y + leaves->spin[i].y);
            leaves->rotation[i].z = wrapAngle(leaves->rotation[i].z + leaves->spin[i].z);
            depth = distanceXZ(&leaves->position[i], &rain->center);
            alpha = (700.0f - depth) / 350.0f;
            if (alpha > 200.0f)
                alpha = 200.0f;
            if (alpha < 64.0f)
                alpha = 64.0f;
            leaves->alpha[i] = (unsigned char)(truncateFloat(alpha) + 55);
            if (depth > 700.0f) {
                leaves->position[i].x = rain->center.x - (leaves->position[i].x - rain->center.x) * 0.9f;
                leaves->position[i].z = rain->center.z - (leaves->position[i].z - rain->center.z) * 0.9f;
                leaves->position[i].y = rain->center.y - (randomUnit() + -0.5f) * 1000.0f;
            }
        }
        break;
    }
    drawRainLeaves(rain, leaves);
}

void updateRainRings(StageRain *rain, RainRings *rings)
{
    int drop;
    float depth;
    for (drop = 0; drop < 16; ++drop) {
        rings->position[drop].x = rain->center.x + (randomUnit() + -0.5f) * 1600.0f;
        rings->position[drop].z = rain->center.z + (randomUnit() + -0.5f) * 1600.0f;
        rings->position[drop].y = 1.0f;
        rings->position[drop].w = 1.0f;
        rings->position[drop].y = terrainHeight(&rings->position[drop]) - 2.0f;
        rings->size[drop] = randomUnit() * 64.0f + 36.0f;
        depth = distanceXYZ(&rings->position[drop], &rain->center);
        if (depth > 1600.0f)
            rings->alpha[drop] = 0;
        else
            rings->alpha[drop] = (unsigned char)truncateFloat((1600.0f - depth) / 1600.0f * 80.0f);
    }
    drawRainRings(rain, rings, randomBelow(3));
}

void updateRainSpray(StageRain *rain, RainSpray *spray)
{
    int drop;
    float depth;
    for (drop = 0; drop < 24; ++drop) {
        spray->position[drop].x = rain->center.x + (randomUnit() + -0.5f) * 1600.0f;
        spray->position[drop].z = rain->center.z + (randomUnit() + -0.5f) * 1600.0f;
        spray->position[drop].y = 1.0f;
        spray->position[drop].w = 1.0f;
        spray->position[drop].y = terrainHeight(&spray->position[drop]);
        spray->size[drop] = randomUnit() * 32.0f + 16.0f;
        depth = distanceXYZ(&spray->position[drop], &rain->center);
        if (depth > 1600.0f)
            spray->alpha[drop] = 0;
        else
            spray->alpha[drop] = (unsigned char)truncateFloat((1600.0f - depth) / 1600.0f * 120.0f);
    }
    drawRainSpray(rain, spray, randomBelow(2));
}
