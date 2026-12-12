#include "enemy.h"
#include "linkage.h"

DATA_SECTION Actor *fallenActors[64] = {};
DATA_SECTION Actor *nearbyFallen[64] = {};
DATA_SECTION float fallenDistance[64] = {};
DATA_SECTION int fallenCount = 0;

int registerFallenActor(Actor *actor)
{
    if (fallenCount >= 64)
        return -1;
    fallenActors[fallenCount] = actor;
    ++fallenCount;
    return 0;
}

void unregisterFallenActor(Actor *actor)
{
    int i, unused = 0;
    // Retail scans the full capacity and leaves the last entry in
    // place after shifting, even when the list was full.
    for (i = 0; i < 64; ++i) {
        if (fallenActors[i] == actor) {
            fallenActors[i] = 0;
            --fallenCount;
            for (int j = i; j < 63; ++j)
                fallenActors[j] = fallenActors[j + 1];
        }
    }
}

int findFallenActors(Actor ***actors, float **distances, Actor *center, float radiusSquared)
{
    int i;
    float distance;
    int nearby = 0;
    Actor *candidate;
    if (!fallenCount)
        return 0;
    for (i = 0; i < fallenCount; ++i) {
        candidate = fallenActors[i];
        distance = distanceSquared(&candidate->position, &center->position);
        if (distance <= radiusSquared) {
            nearbyFallen[nearby] = candidate;
            fallenDistance[nearby] = distance;
            ++nearby;
        }
    }
    *actors = nearbyFallen;
    *distances = fallenDistance;
    return nearby;
}

void resetFallenActors()
{
    fallenCount = 0;
}
