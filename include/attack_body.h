#pragma once

#include "stage.h"

struct AttackBody : CollisionBody {
    Vec4 direction;
    Actor *owner;
};

struct AttackPulse : AttackBody {
    struct WaveRibbon *ribbon;
    short hit, unknownBA;
    float speed, distance;
    unsigned unknownC4;
    short phase;
};

void initAttackBody(AttackBody *body, Actor *owner, float damage, float radius,
                    float height, unsigned flags, signed char shape);
