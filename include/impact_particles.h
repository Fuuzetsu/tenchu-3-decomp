#pragma once

#include "replay_effects.h"

template <int Count> struct ImpactCloud : Task {
    Vec4 origin, position[Count], velocity[Count];
    float radius[Count];
    short tile[Count];
    unsigned char alpha[Count];
    short life[Count], timer, phase[Count];
};

struct ImpactSparks : Task {
    Vec4 origin, point[20][4], velocity[20];
    unsigned char alpha[20];
    short life[20], timer, phase[20];
};
