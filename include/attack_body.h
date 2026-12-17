#pragma once

#include "stage.h"

struct AttackBody : CollisionBody {
    Vec4 direction;
    Actor *owner;
};

struct AttackPulse : AttackBody {
    union { struct WaveRibbon *ribbon; struct FlyingOfuda *effect; };
    union { short hit, stopped; };
    short triggered;
    float speed, distance;
    unsigned unknownC4;
    short phase, timer;
};

void initAttackBody(AttackBody *body, Actor *owner, float damage, float radius,
                    float height, unsigned flags, signed char shape);
