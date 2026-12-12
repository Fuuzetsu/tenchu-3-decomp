#include "lighting.h"

// Insert each in-range point light into the two closest slots. A displaced
// entry is still eligible for the second slot, including its original ID.
#define CONSIDER_LIGHT(slot)                                                  \
    if (sourcePtr->enabled && sourcePtr->type == 0) {                         \
        squared = distanceSquared(position, &sourcePtr->position);            \
        currentIndex = (slot);                                               \
        lengthFromLight = (sourcePtr->radius * 2.5f) * (sourcePtr->radius * 2.5f); \
        if (squared < lengthFromLight) {                                      \
            for (place = 0; place < 2; ++place) {                             \
                if (squared < closestDistances[place]) {                      \
                    otherDistance = closestDistances[place];                 \
                    closestDistances[place] = squared;                       \
                    squared = otherDistance;                                 \
                    swapIndex = lightIds[place];                             \
                    lightIds[place] = currentIndex;                          \
                    currentIndex = swapIndex;                                \
                }                                                            \
            }                                                                \
        }                                                                    \
    }

void nearestLights(ModelLighting *model, float *strength, const Vec4 *position)
{
    int lightIds[2];
    float squared;
    int lightSlot;
    float closestDistances[2];
    Vec4 offset;
    float otherDistance = 100000000.0f;
    Light *sourcePtr = lights;
    float range, lengthFromLight;

    closestDistances[0] = closestDistances[1] = 10000000000.0f;
    lightIds[0] = lightIds[1] = 0;
    {
        int swapIndex, currentIndex, place;
        for (lightSlot = 0; lightSlot < 32; ++lightSlot) {
            CONSIDER_LIGHT(lightSlot)
            ++sourcePtr;
        }
        sourcePtr = &lights[FirstDynamicLight];
        for (lightSlot = 0; lightSlot < dynamicLightCount; ++lightSlot) {
            CONSIDER_LIGHT(lightSlot + FirstDynamicLight)
            ++sourcePtr;
        }
    }

    model->nearest[0] = lightIds[0];
    model->nearest[1] = lightIds[1];

    // Slot zero is also used when no candidates pass the filter.
    *strength = 0.0f;
    sourcePtr = &lights[lightIds[0]];
    subtractPosition(&offset, position, &sourcePtr->position);
    lengthFromLight = length(&offset);
    range = sourcePtr->radius;
    if (lengthFromLight <= range * 1.5f)
        *strength = 1.0f;
    else
        *strength = 1.0f - (lengthFromLight - range * 1.5f) / (range * 1.5f);
}
