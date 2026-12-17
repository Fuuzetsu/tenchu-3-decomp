#include "guard_stance.h"
#include "linkage.h"

// Character indices, in groups of five. Most characters share the
// same hide and show frames. The two final fields are always ten.
#define COMMON {122, 50, 10, 10}
DATA_SECTION StanceFrames stanceFrames[113] = {
    COMMON, COMMON, COMMON, COMMON, COMMON, // 0
    COMMON, COMMON, COMMON, COMMON, COMMON, // 5
    COMMON, COMMON, COMMON, COMMON, COMMON, // 10
    COMMON, COMMON, COMMON, COMMON, COMMON, // 15
    COMMON, COMMON, COMMON, COMMON, COMMON, // 20
    COMMON, COMMON, COMMON, COMMON, COMMON, // 25
    COMMON, COMMON, COMMON, COMMON, COMMON, // 30
    COMMON, COMMON, COMMON, COMMON, {36, 30, 10, 10}, // 35
    COMMON, COMMON, COMMON, COMMON, COMMON, // 40
    COMMON, {36, 30, 10, 10}, COMMON, COMMON, {36, 30, 10, 10}, // 45
    COMMON, COMMON, {40, 17, 10, 10}, {41, 21, 10, 10}, {56, 21, 10, 10}, // 50
    {40, 17, 10, 10}, {41, 21, 10, 10}, {36, 30, 10, 10}, COMMON, COMMON, // 55
    COMMON, COMMON, COMMON, {122, 30, 10, 10}, COMMON, // 60
    COMMON, COMMON, COMMON, COMMON, COMMON, // 65
    COMMON, {56, 50, 10, 10}, COMMON, {36, 30, 10, 10}, COMMON, // 70
    COMMON, COMMON, COMMON, COMMON, COMMON, // 75
    COMMON, COMMON, COMMON, COMMON, COMMON, // 80
    COMMON, COMMON, COMMON, COMMON, COMMON, // 85
    COMMON, COMMON, COMMON, COMMON, COMMON, // 90
    COMMON, COMMON, COMMON, COMMON, COMMON, // 95
    COMMON, COMMON, COMMON, COMMON, COMMON, // 100
    COMMON, COMMON, COMMON, {42, 32, 10, 10}, COMMON, // 105
    COMMON, {36, 30, 10, 10}, COMMON, // 110
};
#undef COMMON

int hasWeaponSound(Actor *actor)
{
    if (!actor->type->attachmentId)
        return 0;
    switch (actor->lighting.modelId) {
    case 18: case 40: case 43: case 46: case 61: case 62:
        return 0;
    }
    return 1;
}

int spottingSoundFrame(Actor *actor)
{
    int frame = 0;
    switch (actor->type->character) {
    case 39:
        frame = 21;
        break;
    case 46: case 49: case 81: case 108:
        frame = 34;
        break;
    case 47: case 50: case 66: case 82: case 109:
        frame = 27;
        break;
    case 48: case 51: case 65: case 110:
        frame = 24;
        break;
    case 52: case 55: case 64: case 80:
        frame = 31;
        break;
    case 53: case 56:
        frame = 40;
        break;
    case 54: case 71:
        frame = 51;
    }
    return frame;
}
