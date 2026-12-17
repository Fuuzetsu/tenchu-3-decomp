#pragma once

#include "stage.h"

struct GasTrap : CollisionBody {
    short phase, timer;
    signed char registered;
};

struct MagmaTrap : CollisionBody {
    Vec4 *paths, *bounds;
    float remaining;
    short phase, delay, count, path;
    signed char registered;
};

extern Vec4 gasVent, magmaPaths[6], magmaBounds[2];

GasTrap *createGasTrap(Vec4 *site);
void updateGasTrap(void *data);
MagmaTrap *createMagmaTrap(Vec4 *paths, short count, float radius, Vec4 *bounds);
void updateMagmaTrap(void *data);

struct TrapCannon : CollisionBody {
    Vec4 target;
    unsigned short phase;
    short delay;
    unsigned short code;
    signed char unknownB6, single, trigger;
    WorldItem *item;
};

extern Vec4 upperCannons[4], sideCannon[2], itemCannons[4], itemCannonTarget;
TrapCannon *createTrapCannon(Vec4 *origin, Vec4 *target, int code, signed char single, signed char trigger);
void fireTrapCannon(void *data);
void fireItemCannon(void *data);
